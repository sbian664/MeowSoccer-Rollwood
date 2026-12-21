"""Offline checks for an unmodified copy. Requires only the Python standard library."""

from pathlib import Path
import base64, csv, gzip, hashlib, json, re, sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "engine"))
from replay import Replay, verify_problems


def expect(cond, detail):
    if not cond:
        raise ValueError(detail)


def main():
    manifest = (ROOT / "SHA256SUMS").read_text().splitlines()
    for row in manifest:
        want, name = row.split("  ", 1)
        path = ROOT / name
        expect(path.resolve().is_relative_to(ROOT) and not path.is_symlink(), name)
        expect(hashlib.sha256(path.read_bytes()).hexdigest() == want, name)
    report = json.loads((ROOT / "reports/MS9-pack.json").read_text())
    for group, name in [("source", report["source_path"]), ("packed", "player.cpp")]:
        raw = (ROOT / name).read_bytes()
        stats = report[group]
        expect(len(raw) == stats["bytes"] and len(raw.decode()) == stats["chars"], name)
        expect(hashlib.sha256(raw).hexdigest() == stats["sha"], name)
    meta = json.loads((ROOT / "models/MS9-support.json").read_text())
    for tag, h in (meta["train"] | meta["dev"]).items():
        expect(
            hashlib.sha256((ROOT / "training/data" / (tag + ".npz")).read_bytes()).hexdigest() == h,
            tag,
        )
    expect(
        hashlib.sha256((ROOT / "models/MS9-support.npz").read_bytes()).hexdigest() == meta["hash"],
        "weights",
    )
    games = sorted((ROOT / "replays").glob("*.txt"))
    expect(len(games) == 2, "sample games")
    for name in games:
        rp = Replay(name)
        problems = verify_problems(rp)
        expect(not problems and not rp.faults, (name, problems[:2], rp.faults[:2]))
        with name.with_suffix(".csv").open() as f:
            times = list(csv.reader(f))
        expect(
            len(times) == len(rp.actions) + 1
            and all(
                len(row) == 5 and int(row[0]) == i and min(map(int, row[1:])) >= 0
                for i, row in enumerate(times[1:])
            ),
            name,
        )
        print(name.name, rp.final.score, len(rp.actions), "verified")
    page = (ROOT / "viewer/index.html").read_text()
    encoded = re.search(r'id="example"[^>]*>([^<]+)', page)[1]
    expect(gzip.decompress(base64.b64decode(encoded)) == games[0].read_bytes(), "viewer sample")
    print(len(manifest), "files OK; release SHA-256", report["packed"]["sha"])


if __name__ == "__main__":
    main()
