"""Local macOS C++17 match runner using the kit's integer simulation."""

import ctypes, sys
import os
import re
import select
import shutil
import subprocess as sp
import tempfile
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ENGINE = HERE.parent / "engine"
sys.path.insert(0, str(ENGINE))
from soccer_engine import Game

ZERO = [0] * 5


def line(values):
    return " ".join(map(str, values))


def build(root, team, source):
    d = root / team
    d.mkdir()
    (d / "bot.cpp").write_text(source, encoding="utf-8")
    shutil.copyfile(ENGINE / "soccer.hpp", d / "soccer.hpp")
    (d / "bits").mkdir()
    shutil.copyfile(HERE / "bits/stdc++.h", d / "bits/stdc++.h")
    compiler = sp.check_output(["xcrun", "--find", "clang++"], text=True).strip()
    sdk = sp.check_output(["xcrun", "--show-sdk-path"], text=True).strip()
    args = [
        "/usr/bin/sandbox-exec",
        "-DROOT=" + str(d),
        "-f",
        HERE / "build.sb",
        compiler,
        "-isysroot",
        sdk,
        "-I.",
        "-std=c++17",
        "-O2",
        "-w",
        "-ferror-limit=3",
        "-fno-caret-diagnostics",
        "bot.cpp",
        "-o",
        "bot",
    ]
    result = sp.run(
        args,
        cwd=d,
        stdin=sp.DEVNULL,
        stdout=sp.DEVNULL,
        stderr=sp.PIPE,
        timeout=40,
        env={"PATH": "/usr/bin:/bin", "TMPDIR": str(d), "HOME": str(d)},
    )
    if result.returncode:
        raise ValueError(team + " 队编译失败\n" + result.stderr[:1600].decode(errors="replace"))
    return d / "bot"


def cpu_us(pid):
    if sys.platform.startswith("linux"):
        return int(Path(f"/proc/{pid}/schedstat").read_text().split()[0]) // 1000
    # Darwin PROC_PIDTASKINFO, total user and system CPU in nanoseconds.
    info = (ctypes.c_uint64 * 16)()
    n = proc_info(pid, 4, 0, ctypes.byref(info), ctypes.sizeof(info))
    if n < 32:
        raise RuntimeError("cannot read process CPU time")
    return (info[2] + info[3]) // 1000


class Player:
    def __init__(self, binary):
        cmd = (
            ["/usr/bin/sandbox-exec", "-DBIN=" + str(binary), "-f", HERE / "run.sb", binary]
            if sys.platform == "darwin"
            else [binary]
        )
        self.p = sp.Popen(
            cmd,
            cwd=binary.parent,
            stdin=sp.PIPE,
            stdout=sp.PIPE,
            stderr=sp.DEVNULL,
            env={"PATH": "/usr/bin:/bin"},
            bufsize=0,
        )
        self.last = self.timeouts = 0
        self.dead = False

    def stop(self):
        if not self.dead:
            self.dead = True
            self.p.kill()
            self.p.wait()
            self.p.stdout.close()
            self.p.stdin.close()

    def action(self, game, i):
        if self.dead:
            return ZERO, None, 0
        s = game.observe(i)
        header = (
            (
                "SOCCER2V2 1\n12000 8000 2000 1000 300 150\n40 9 10 97 100\n800 500 5\n"
                "4 5 1 2 1 2\n1200 300 255\n%d 30 1000\n" % (i % 2)
            )
            if game.t == 0
            else ""
        )
        msg = [
            line([s[k] for k in ("t", "left", "me_score", "opp_score", "mate_msg")]),
            line(s["ball"]),
            *map(line, s["pl"]),
        ]
        try:
            self.p.stdin.write((header + "\n".join(msg) + "\n").encode())
            deadline = time.monotonic() + (5 if not game.t else 1)
            buf = b""
            while b"\n" not in buf.lstrip():
                if not select.select([self.p.stdout], [], [], max(0, deadline - time.monotonic()))[
                    0
                ]:
                    self.stop()
                    return ZERO, "lost", 0
                block = os.read(self.p.stdout.fileno(), 4096)
                if not block:
                    raise BrokenPipeError
                buf += block
                if len(buf) > 4096:
                    self.stop()
                    return ZERO, "output_limit", 0
        except OSError:
            self.stop()
            return ZERO, "crash", 0
        now = cpu_us(self.p.pid)
        elapsed = max(0, now - self.last)
        self.last = now
        if elapsed > (30000 if game.t else 1000000):
            self.timeouts += 1
            if self.timeouts >= 30:
                self.stop()
                return ZERO, "timeout_limit", elapsed
            return ZERO, "timeout", elapsed
        tok = buf.split()
        if len(tok) != 5 or not all(re.fullmatch(rb"[+-]?[0-9]{1,20}", t) for t in tok):
            return ZERO, "invalid", elapsed
        a = list(map(int, tok))
        if max(map(abs, a)) > 10**9:
            return ZERO, "invalid", elapsed
        return a, None, elapsed


def match(data):
    if not Path("/usr/bin/sandbox-exec").exists():
        raise ValueError("源码对打请在 Mac 上启动回放室")
    with tempfile.TemporaryDirectory(prefix="meow-", dir="/tmp") as d:
        root = Path(d).resolve()
        with ThreadPoolExecutor(2) as pool:
            bins = list(pool.map(lambda k: build(root, k, data[k]["source"]), "AB"))
        return play(data, bins)


def play(data, bins):
    """Run two compiled, trusted local bots. The web endpoint only calls match on macOS."""
    global proc_info
    if sys.platform == "darwin":
        proc_info = ctypes.CDLL("/usr/lib/libproc.dylib").proc_pidinfo
    elif not sys.platform.startswith("linux"):
        raise ValueError("Requires macOS or Linux")
    seed, first = int(data["seed"]), int(data["first"])
    if not 0 <= seed <= 4294967295 or first not in (0, 1):
        raise ValueError("种子或先手无效")
    timing = ["step,A1_us,A2_us,B1_us,B2_us"]
    names = [re.sub(r"[\x00-\x20/\\]+", "_", data[k]["name"])[:96] or k for k in "AB"]
    g = Game(seed=seed, first_kick=first, log=True)
    log = [
        "SOCCER2V2-REPLAY 2",
        "CFG " + line(f"{k}={v}" for k, v in g.cfg.items()),
        f"SEED {seed}",
        f"FIRST_KICK {first}",
    ]
    for i in range(4):
        log.append(f"PLAYER {i} {'AB'[i // 2]} {i % 2 + 1} {names[i // 2]}")
    log += ["LIMITS 30.000 1000.000", "STEPS 1200"]

    def record():
        for kind, t, *args in g.events:
            if kind in ("kickoff", "kick", "goal", "stall"):
                log.append(f"EV {t} {kind} " + line(args))
        g.events.clear()
        log.append(
            "S "
            + line(
                [g.t, *g.score, g.bx, g.by, g.bvx, g.bvy]
                + [v for row in zip(g.px, g.py, g.pvx, g.pvy, g.cd) for v in row]
            )
        )

    players = []
    try:
        for i in range(4):
            players.append(Player(bins[i // 2]))
        deadline = time.monotonic() + 100
        record()
        while not g.over:
            if time.monotonic() > deadline:
                raise ValueError("整局超时，未生成完整回放")
            acts, times = [], []
            for i, p in enumerate(players):
                action, fault, us = p.action(g, i)
                acts.append(action)
                times.append(us)
                if fault:
                    log.append(f"F {g.t} {i} {fault} {us}us")
            log.append(f"{g.t} | " + " | ".join(map(line, acts)))
            timing.append(",".join(map(str, [g.t, *times])))
            g.step(acts)
            record()
    finally:
        for p in players:
            p.stop()
    log.append("END " + line(g.score) + " " + g.digest())
    return "\n".join(log) + "\n", "\n".join(timing) + "\n"
