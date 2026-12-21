"""Rebuild the submitted C++ file from MS9 and test the decoded tensors."""

from pathlib import Path
import argparse, hashlib, json, subprocess, tempfile

from scan import ENGINE
from minify import quote_safe, short
from literals import recode, token, digits
from tokenpack import reduce, prune
from verify import check_source
from route import route

ROOT = ENGINE.parent


def tokens(path):
    text = subprocess.check_output(
        ["c++", "-std=c++17", "-I", str(ENGINE), "-P", "-E", path], text=True
    )
    return [digits(s) for s in token.findall(text) if not s.isspace()]


def pack(source, output, check_release):
    if not __debug__:
        raise RuntimeError("Run without -O so all codec checks are enabled")
    raw = source.read_text(encoding="utf-8")
    if source.resolve() == output.resolve() or output.resolve() == (ROOT / "player.cpp").resolve():
        raise ValueError("Choose a separate output file")
    if route(raw, 16)["error"] != 0:
        raise ValueError("This recipe requires a lossless 16-bit route head")
    reduced = short(quote_safe(raw))
    packed = reduce(prune(recode(reduced)))
    data = packed.encode("utf-8")
    within = len(packed) <= 262144 and len(data) <= 1048576
    print("chars", len(packed), "bytes", len(data), "within entry limits", within, flush=True)
    output.parent.mkdir(exist_ok=True, parents=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as tmp:
        a, b = Path(tmp) / "base.cpp", Path(tmp) / "packed.cpp"
        a.write_text(reduced, encoding="utf-8")
        b.write_bytes(data)
        assert tokens(a) == tokens(b), "preprocessor token mismatch"
        subprocess.run(
            ["c++", "-std=c++17", "-I", str(ENGINE), "-fsyntax-only", "-Werror=return-type", b],
            check=True,
        )
        check = check_source(b, source, source.stem, 16)
        if check_release:
            report = json.loads((ROOT / "reports/MS9-pack.json").read_text())
            assert check == report["verified"], check
            assert within and data == (ROOT / "player.cpp").read_bytes(), (
                "submitted source mismatch"
            )
        b.replace(output)
    print(hashlib.sha256(data).hexdigest(), output)


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "--source",
        type=Path,
        help="MS9-compatible player. The default source also checks the reference file.",
    )
    p.add_argument("--out", type=Path, default=ROOT / "build/packed.cpp")
    args = p.parse_args()
    pack(args.source or ROOT / "src/MS9.cpp", args.out, args.source is None)
