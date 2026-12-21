"""Feed the same public history to two C++ players with a constant clock. For offline comparison only."""

from pathlib import Path
import argparse, os, subprocess, sys, tempfile

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "engine"))
from replay import Replay, verify_problems


def stream(rp, i):
    rows = [
        "SOCCER2V2 1",
        "12000 8000 2000 1000 300 150",
        "40 9 10 97 100",
        "800 500 5",
        "4 5 1 2 1 2",
        "1200 300 255",
        f"{i % 2} 30 1000",
    ]
    for step in rp.obs:
        o = step[i]
        rows.append(" ".join(str(o[k]) for k in ("t", "left", "me_score", "opp_score", "mate_msg")))
        rows.extend(" ".join(map(str, pl)) for pl in (o["ball"], *o["pl"]))
    return ("\n".join(rows) + "\n").encode()


def actions(exe, data, n):
    r = subprocess.run([exe], input=data, stdout=subprocess.PIPE, timeout=90, check=True)
    rows = [tuple(map(int, line.split())) for line in r.stdout.splitlines() if line.strip()]
    if len(rows) != n or any(len(row) != 5 or max(map(abs, row)) > 10**9 for row in rows):
        raise ValueError(f"{exe}: incomplete or invalid commands")
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--base", type=Path, default=ROOT / "src/MS9.cpp")
    ap.add_argument("--candidate", type=Path, default=ROOT / "player.cpp")
    ap.add_argument(
        "replays", type=Path, nargs="*", default=sorted((ROOT / "replays").glob("*.txt"))
    )
    args = ap.parse_args()
    if not args.replays:
        ap.error("no reference games")
    with tempfile.TemporaryDirectory() as tmp:
        folder = Path(tmp)
        freeze = folder / "clock.cpp"
        freeze.write_text(
            '#include <ctime>\nextern "C" std::clock_t clock() noexcept(noexcept(std::clock())) { return 0; }\n'
        )
        bins = [folder / "base", folder / "candidate"]
        for src, out in zip([args.base, args.candidate], bins):
            subprocess.run(
                [
                    os.environ.get("CXX", "c++"),
                    "-O2",
                    "-std=c++17",
                    "-I",
                    ROOT / "engine",
                    src,
                    freeze,
                    "-o",
                    out,
                ],
                check=True,
            )
        total = diff = 0
        for game in args.replays:
            r = Replay(game)
            issues = verify_problems(r)
            if issues:
                raise ValueError(issues[:3])
            for i in range(4):
                data = stream(r, i)
                a, b = [actions(binary, data, len(r.obs)) for binary in bins]
                wrong = [t for t, (x, y) in enumerate(zip(a, b)) if x != y]
                if wrong:
                    print(game.name, i, len(wrong), "different, first step", wrong[0])
                total += len(a)
                diff += len(wrong)
        print(total, "commands", diff, "different")
        return int(diff != 0)


if __name__ == "__main__":
    sys.exit(main())
