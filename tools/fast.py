"""Swap seats at fixed kickoff and seed. Only readable team controllers are supported."""

import argparse, csv, json, subprocess, sys, tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "training/sampler"))
from sample import compile_source, team


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("a", type=Path, nargs="?", default=ROOT / "src/MS9.cpp")
    p.add_argument("b", type=Path, nargs="?", default=ROOT / "src/MS8.cpp")
    p.add_argument("--seed", type=int, default=867)
    p.add_argument("--pairs", type=int, default=1)
    opt = p.parse_args()
    if opt.seed < 0 or opt.pairs < 1 or opt.seed + opt.pairs > 2**31:
        p.error("invalid schedule")
    root = ROOT / "build"
    root.mkdir(exist_ok=True)
    dest = Path(tempfile.mkdtemp(prefix="paired-", dir=root))
    print(opt.a.name, "vs", opt.b.name, dest, flush=True)
    faults = []
    scores = []
    with tempfile.TemporaryDirectory() as tmp, (dest / "games.csv").open("w", newline="") as out:
        write = csv.writer(out).writerow
        write(
            "seed,A_seat,A_kicks_first,A_goals,B_goals,A_hold,A_lost,A_steal,A_conceded,A_timeouts,B_timeouts,digest".split(
                ","
            )
        )
        exe = Path(tmp) / "pair"
        libs = [Path(tmp) / (k + ".so") for k in "ab"]
        compile_source(Path(__file__).with_name("pair.cpp").read_text(), exe)
        for path, lib in zip((opt.a, opt.b), libs):
            compile_source(team(path.read_text()), lib, True)
        for seed in range(opt.seed, opt.seed + opt.pairs):
            for seat in [0, 1]:
                raw = dest / f"{seed}-{seat}.csv"
                try:
                    result = subprocess.run(
                        [exe, *libs, str(seed), str(seat), raw],
                        capture_output=True,
                        timeout=90,
                        text=True,
                    )
                except subprocess.TimeoutExpired:
                    faults.append(dict(seed=seed, seat=seat, fault="incomplete"))
                    continue
                if result.returncode:
                    code = result.returncode
                    reason = {43: "invalid", 44: "incomplete"}.get(
                        code, "crash" if code < 0 else "runtime"
                    )
                    faults.append(dict(seed=seed, seat=seat, fault=reason, code=code))
                    continue
                row = result.stdout.strip().split(",")
                a, b = int(row[0]), int(row[1])
                write([seed, seat, int((seed & 1) == seat), *row])
                scores.append((1 + (a > b) - (a < b)) / 2)
                if row[6:8] != ["0", "0"]:
                    faults.append(dict(seed=seed, seat=seat, fault="timeout", counts=row[6:8]))
    (dest / "faults.json").write_text(json.dumps(faults, indent=2) + "\n")
    print(
        "A wins/draws/losses",
        *(scores.count(k) for k in (1, 0.5, 0)),
        "games with faults",
        len(faults),
    )
    return int(len(scores) != 2 * opt.pairs)


if __name__ == "__main__":
    sys.exit(main())
