"""Two games per seed with opposite kickoffs, using the four standard player processes."""

import argparse, collections, json, os, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "viewer"))
import duel


def compile_bot(path, binary):
    subprocess.run(
        [
            os.environ.get("CXX", "c++"),
            "-std=c++17",
            "-O2",
            "-I",
            str(ROOT / "engine"),
            str(path.resolve()),
            "-o",
            str(binary),
        ],
        check=True,
    )


def run():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("a", nargs="?", type=Path, default=ROOT / "player.cpp")
    ap.add_argument("b", nargs="?", type=Path, default=ROOT / "opponents" / "MS4.cpp")
    ap.add_argument("--seed", type=int, default=867)
    ap.add_argument("--pairs", type=int, default=1)
    args = ap.parse_args()
    if args.pairs < 1 or args.seed < 0 or args.seed + args.pairs > 2**32:
        ap.error("invalid schedule")
    paths = [args.a, args.b]
    meta = {
        k: {"name": "MS9" if p.resolve() == ROOT / "player.cpp" else p.stem}
        for k, p in zip("AB", paths)
    }
    root = ROOT / "build" / "games"
    root.mkdir(parents=True, exist_ok=True)
    dest = Path(tempfile.mkdtemp(prefix=f"{args.seed}-", dir=root))
    print(dest, flush=True)
    result = []
    failed = False
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        bins = [Path(tmp).resolve() / k for k in "AB"]
        for path, binary in zip(paths, bins):
            compile_bot(path, binary)
        for seed in range(args.seed, args.seed + args.pairs):
            for first in (0, 1):
                key = f"{seed}-{'AB'[first]}"
                item = dict(seed=seed, first=first, **meta)
                try:
                    text, csv = duel.play(item, bins)
                    replay = dest / (key + ".txt")
                    replay.write_text(text)
                    replay.with_suffix(".csv").write_text(csv)
                    faults = collections.Counter(
                        line.split()[3] for line in text.splitlines() if line.startswith("F ")
                    )
                    a, b = map(int, text.splitlines()[-1].split()[1:3])
                    item.update(score=[a, b], points=(1 + (a > b) - (a < b)) / 2, faults=faults)
                    if set(faults) - {"timeout"}:
                        failed = True
                    print(key, a, b, dict(faults), flush=True)
                except (ValueError, OSError, RuntimeError) as exc:
                    failed = True
                    item.update(incomplete=str(exc))
                    print(key, "incomplete", exc, flush=True)
                result.append(item)
                (dest / "results.json").write_text(
                    json.dumps(result, indent=2, ensure_ascii=False) + "\n"
                )
    scores = [r["points"] for r in result if "points" in r]
    print(
        "A wins/draws/losses",
        *(scores.count(k) for k in (1, 0.5, 0)),
        "incomplete",
        len(result) - len(scores),
    )
    return int(failed)


if __name__ == "__main__":
    sys.exit(run())
