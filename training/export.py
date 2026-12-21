"""Build the full and pruned MS9 players from MS8."""

from pathlib import Path
import argparse, hashlib, json, sys
import numpy as np

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
BASE = ROOT / "src" / "MS8.cpp"
META = json.loads((ROOT / "models" / "MS9-support.json").read_text())
BUILD = ROOT / "build"


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


sys.path.insert(0, str(ROOT / "codec"))
import tensors as packnet
from prune import change, prune_player

WEIGHTS = ROOT / "models" / "MS9-support.npz"


def read_base():
    if sha(BASE) != "35da9fe1beaf098669b2487a88cf0c8cdf7ddaf3526401f2bd2c8956ea4d0d3a":
        raise ValueError("unexpected MS8 template")
    return BASE.read_text()


def attach_support(s, body):
    s = change(
        s,
        "struct Memory{",
        "struct Memory{\nstruct Choice822{int due=-1,who=-1,last=-2,mode=0;double sign=0.;}off822;",
    )
    pos = "template<class Policy>inline Team canonical(Frame s,Memory&mem,Policy&policy){"
    s = change(
        s, pos, (HERE / "support.inc").read_text().replace("PICK_SUPPORT_ACTION", body) + "\n" + pos
    )
    return change(
        s,
        "    lead602::select604(s,mem,action,f);",
        """    lead602::select604(s,mem,action,f);
if(!canKick&&!contested&&mem.valid&&mem.receiver==f.who&&mem.due==s.t+f.t&&mem.receiver>=0&&!mem.shotMode)
    support822::run(s,mem,action,f);""",
    )


def quant(name, w, b, pack=True):
    h = len(w)
    k = (-h) % 8
    w = np.pad(w, ((0, k), (0, 0)))
    b = np.pad(b, (0, k))
    sc = np.maximum(abs(w).max(1) / 127, 1.0e-9).astype("<f4")
    code = np.rint(w / sc[:, None]).clip(-127, 127).astype("i1")
    blob = packnet.pack(b.astype("<f4").tobytes() + sc.tobytes() + code.T.tobytes())
    return "static const Tensor<%d,%d> %s(%s);\n" % (w.shape[1], len(w), name, blob), code[
        :h
    ].astype("f4") * sc[:h, None]


modes = ["net", "plain", "space", "gate", "flex"]


def rule(s):
    name, d = s.split("_")
    return "Rule{%d,%.8ff}" % (modes.index(name), float(d))


def netcode(net, expr, log=""):
    s = (HERE / "inference.inc").read_text()
    p = META
    with np.load(net, allow_pickle=False) as data:
        w = {k: data[k] for k in "abcdef"}
    for (a, b), ni, no in zip(["ab", "cd", "ef"], p["shape"], p["shape"][1:]):
        if (
            w[a].shape != (no, ni)
            or w[b].shape != (no,)
            or not (np.isfinite(w[a]).all() and np.isfinite(w[b]).all())
        ):
            raise ValueError("invalid tensor " + a + "/" + b)
    table = "".join(
        quant("head%d" % i, w[a], w[b])[0] for i, (a, b) in enumerate(["ab", "cd", "ef"])
    )
    co = ",".join("{" + ",".join("%.8ff" % v for v in u) + "}" for u in p["weights"])
    for k, v in [
        ("POLICY_RULE", expr),
        ("FEATURE_IDS", ",".join(map(str, p["focus"]))),
        ("VALUE_COEFFICIENTS", co),
        ("CHOICE_TRACE", log),
        ("SUPPORT_TENSORS", table),
    ]:
        s = change(s, k, v)
    return s


def make_player(net, pol):
    return attach_support(read_base(), netcode(net, rule(pol)))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("run without -O")
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--weights", type=Path, default=WEIGHTS)
    weights = ap.parse_args().weights
    reference = weights.resolve() == WEIGHTS.resolve()
    if reference and sha(weights) != META["hash"]:
        raise ValueError("MS9-support checksum mismatch")
    full = make_player(weights, "flex_0.065")
    slim = prune_player(full)
    if reference:
        assert (
            hashlib.sha256(full.encode()).hexdigest()
            == "12c2d8a45582f5c46656579f2b12cab10f693d05ee47bfb4ec252d42f9c8959c"
        )
        assert slim.encode() == (ROOT / "src" / "MS9.cpp").read_bytes()
    BUILD.mkdir(exist_ok=True)
    for name, body in (("MS9-full.cpp", full), ("MS9.cpp", slim)):
        path = BUILD / name
        path.write_bytes(body.encode())
        print(path, sha(path))
