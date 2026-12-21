"""Fork identical MS8 histories at off-ball decisions. Run on trusted local players."""

import argparse, os, subprocess, sys, tempfile, json
from pathlib import Path
import numpy as np

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
from export import ROOT, BUILD, attach_support, read_base, change


def read(name):
    return (HERE / name).read_text()


def team(source):
    return source[: source.rindex("int main(")] + (ROOT / "codec/team.inc").read_text() + "\n"


def compile_source(text, out, lib=False):
    cmd = [
        os.environ.get("CXX", "c++"),
        "-O2",
        "-ffp-contract=fast",
        "-std=c++17",
        "-I",
        str(HERE),
        "-I",
        str(ROOT / "engine"),
        "-Werror=return-type",
    ]
    if lib:
        cmd += ["-shared", "-fPIC", "-fvisibility=hidden"]
        if sys.platform != "darwin":
            cmd += ["-Wl,-Bsymbolic"]
    subprocess.run(
        [*cmd, "-x", "c++", "-", "-ldl", "-o", str(out)], input=text.encode(), check=True
    )


def simulator():
    s = attach_support(read_base(), read("probe.inc"))
    s = change(s, "start=tick?std::clock():-1;", "start=-1;")
    marker = "    int k=winner;\n    auto result=p.use(k,s,mem);"
    s = change(s, marker, read("markers.inc") + marker)
    return "\n".join(
        [read("fork.h"), read("branch.h"), team(s), read("step.inc"), read("trace.cpp")]
    )


def schedule(seed, n, mode):
    for i in range(n):
        z = np.zeros(36, "i4")
        z[:7] = seed + i, i % 2, 1200, 0, 0, 1, (i // 2) % 2
        z[34:] = [12, 2]
        if mode == "kick":
            rng = np.random.default_rng(seed + i)
            z[2] = rng.integers(54, 236)
            z[3] = -int(rng.random() < 0.4)
            z[35] = 1 if z[2] < 130 else 2
        yield z


def collect(exe, peer, z):
    buf = subprocess.check_output([exe, peer], input=z.tobytes(), timeout=120)
    a = np.frombuffer(buf, dtype="i4")
    n = a[1]
    end = 5 + n * 372
    assert a[0] == z[0] and 0 <= n <= 32 and end + a[2] * 4 == len(a)
    return a[5:end].reshape(n, 372), a[:5], a[end:].reshape(-1, 4)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--seed", type=int, default=8670001)
    ap.add_argument("--games", type=int, default=6)
    ap.add_argument("--mode", choices=["kick", "full"], default="kick")
    ap.add_argument("--peer", choices=["MS8", "MS9"], default="MS9")
    opt = ap.parse_args()
    if not __debug__ or opt.seed < 0 or opt.games < 1 or opt.seed + opt.games > 2**31:
        ap.error("use nonnegative signed 32-bit seeds and run Python without -O")
    BUILD.mkdir(parents=True, exist_ok=True)
    dest = Path(tempfile.mkdtemp(prefix=f"forks-{opt.seed}-", dir=BUILD))
    print(dest, flush=True)
    (dest / "config.json").write_text(json.dumps(vars(opt), indent=2) + "\n")
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "fork"
        peer = Path(tmp) / "peer.so"
        compile_source(simulator(), exe)
        compile_source(team((ROOT / "src" / (opt.peer + ".cpp")).read_text()), peer, True)
        cfg = np.stack(list(schedule(opt.seed, opt.games, opt.mode)))
        records = []
        faults = []
        for z in cfg:
            try:
                records.append(collect(exe, peer, z))
            except (subprocess.SubprocessError, AssertionError, ValueError, IndexError) as exc:
                faults.append(dict(seed=int(z[0]), error=repr(exc)))
        (dest / "faults.json").write_text(json.dumps(faults, indent=2) + "\n")
        if not records:
            raise RuntimeError("no complete games, see faults.json")
    d, a, tm = [np.vstack(q) for q in zip(*records)]
    np.savez_compressed(dest / "timing.npz", game=a, ns=tm)
    if faults:
        raise RuntimeError("incomplete batch, see faults.json")
    h = d[:, :12]
    x = d[:, 12:300].view("f4").reshape(-1, 3, 96)
    y = d[:, 300:].reshape(-1, 3, 24)
    assert (
        np.isfinite(x).all() and (y[:, 0, 1] == 1).all() and np.array_equal(y[:, 1:, 1], h[:, 7:9])
    )
    assert np.all(y[:, 0, 0] == np.repeat(a[:, 3], a[:, 1]))
    print(
        len(a),
        "games",
        len(h),
        "decisions",
        y[:, :, 1].sum(0),
        "valid",
        "over 30ms",
        np.sum(tm > 30000000, axis=0),
    )
    if not len(h):
        raise RuntimeError("no decisions sampled, try more games")
    np.savez_compressed(
        dest / "sample.npz", h=h, x=x, y=y, game=a, peers=np.repeat(opt.peer, len(a)), cfg=cfg
    )


if __name__ == "__main__":
    main()
