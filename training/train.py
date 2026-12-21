"""Train the support head on complete counterfactual continuations."""

from pathlib import Path
import argparse, hashlib, json
import numpy as np

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
META = json.loads((ROOT / "models" / "MS9-support.json").read_text())
DATA = HERE / "data"
BUILD = ROOT / "build"


def sha(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


from types import SimpleNamespace
import torch
from torch import nn
from torch.nn import functional as F

device = "cuda" if torch.cuda.is_available() else "cpu"
CURVE = np.array(
    [
        0.7527772784233093,
        0.7609842419624329,
        0.7838338017463684,
        0.8311631083488464,
        0.9016326665878296,
        0.9706242084503174,
        1.0,
        0.9706242084503174,
        0.9016326665878296,
    ],
    dtype="f4",
)


def T(a, dtype=torch.float32):
    return torch.as_tensor(a, dtype=dtype, device=device)


def fold_normalization(net, mean, scale):
    w = [v.detach().cpu().numpy().copy() for v in net.parameters()]
    w[0] /= scale[None]
    w[1] -= w[0] @ mean
    return dict(zip("abcdef", w))


focus = [40, 41, 42, 43] + [
    a + j for a in (47, 70) for j in (0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 19)
]
assert len(focus) == 32
names = [
    "points",
    "conversion",
    "first_goal",
    "bell6",
    "lost",
    "dry",
    "on_time",
    "continue",
    "shot_now",
    "shot_two",
    "forward",
    "quality",
    "second_forward",
    "same_out",
    "deep",
]
W = np.array(
    [
        [
            1.15,
            0.34,
            0.18,
            0.13,
            -0.28,
            -0.16,
            0.11,
            0.18,
            0.02,
            0.10,
            0.12,
            0.085,
            0.055,
            -0.025,
            -0.057,
        ],
        [
            1.15,
            0.47,
            0.19,
            0.16,
            -0.18,
            -0.21,
            0.10,
            0.14,
            0.05,
            0.12,
            0.11,
            0.075,
            0.048,
            -0.016,
            -0.043,
        ],
        [
            1.15,
            0.64,
            0.23,
            0.09,
            -0.095,
            -0.26,
            0.07,
            0.04,
            0.14,
            0.12,
            0.06,
            0.042,
            0.016,
            -0.003,
            -0.012,
        ],
    ],
    "f4",
)


def labels(h, y):
    clean = y[:, :, 8] > 0
    convert = y[:, :, 22] > 0
    first = y[:, :, 2] == 1
    more = (y[:, :, 19] > 0) | convert
    late = np.maximum(y[:, :, 22] - 1, 0)
    bell = convert * (late <= 8) * CURVE[late.clip(0, 8)]
    pts = 0.5 + 0.5 * np.sign(y[:, :, 0])
    direct = y[:, :, 11] > 0
    # Saturate velocity/angle variations. Do not pay count for chains of short passes.
    fw = clean * (y[:, :, 10] > 0)
    quality = (
        clean
        * (0.55 * (1.0 - np.exp(-0.70 * y[:, :, 12])) + 0.45 * (y[:, :, 13] / 2800.0).clip(0, 1))
        * (0.48 + 0.52 * more)
    )
    return np.stack(
        [
            pts,
            convert,
            first,
            bell,
            y[:, :, 5] > 0,
            y[:, :, 2] == 0,
            clean,
            more,
            direct,
            direct | (y[:, :, 21] > 0),
            fw,
            quality,
            y[:, :, 20] > 0,
            y[:, :, 15],
            y[:, :, 16],
        ],
        2,
    ).astype("f4")


def coef(h):
    spare = 1200.0 - h[:, 1] - h[:, 2] - (12000.0 - h[:, 5]) / 735.0 - 4.0 * (h[:, 4] < 0)

    def smooth(v):
        a = v.clip(0, 1)
        return a * a * (3.0 - 2.0 * a)

    early = smooth((spare - 21.0) / 60.0)
    late = 1.0 - smooth((spare - 4.0) / 23.0)
    return (np.stack([early * (1 - late), (1 - early) * (1 - late), late], 1) @ W).astype("f4")


def load_samples(tags):
    v = []
    source = {}
    peers = []
    domains = []
    for k in tags:
        path = k if isinstance(k, Path) else DATA / (k + ".npz")
        src = sha(path)
        if not isinstance(k, Path) and src != (META["train"] | META["dev"])[k]:
            raise ValueError("modified dataset: " + str(path))
        k = path.stem
        with np.load(path, allow_pickle=False) as file:
            r = {name: file[name] for name in ("h", "x", "y", "peers", "game")}
        if len(r["h"]) == 0:
            raise ValueError("no decisions: " + k)
        assert np.array_equal(r["h"][:, 0], np.repeat(r["game"][:, 0], r["game"][:, 1]))
        assert len(set(r["game"][:, 0])) == len(r["game"]) and (r["y"][:, 0, 1] == 1).all()
        v.append(r)
        source[k] = src
        peers.extend(np.repeat(r["peers"], r["game"][:, 1]))
        domains.extend([k] * len(r["h"]))
    seeds = np.concatenate([d["game"][:, 0] for d in v])
    if len(set(seeds)) != len(seeds):
        raise ValueError("reused seed across shards")
    h, x, y = [np.vstack([p[k] for p in v]) for k in ("h", "x", "y")]
    rel = x[:, :, focus]
    X = np.concatenate([x, rel - rel[:, :1]], 2)
    assert (
        np.isfinite(X).all() and np.abs(X[:, 0, 0] * 160 - (1200 - h[:, 1] - h[:, 2])).max() < 0.001
    )
    _, ix, cnt = np.unique(h[:, 0], return_inverse=True, return_counts=True)
    w = cnt[ix] ** (-0.68)
    w *= np.where(np.isin(peers, ["practice-a", "practice-b", "practice-c"]), 1.28, 1.0)
    w *= np.where(np.isin(domains, ["MS9-full", "MS9-dev"]), 1.35, 1.0)
    return SimpleNamespace(
        seeds=seeds,
        h=h,
        x=X,
        y=labels(h, y),
        c=coef(h),
        w=(w / w.mean()).astype("f4"),
        src=source,
        peers=np.array(peers),
        ok=y[:, :, 1].astype(bool),
        raw=y,
        domain=domains,
    )


def train(tags, vt, seed, steps=30):
    tr = load_samples(tags)
    dv = load_samples(vt)
    if set(tr.seeds) & set(dv.seeds):
        raise ValueError("overlapping train/dev seeds")
    assert np.array_equal(focus, META["focus"]) and np.array_equal(W, META["weights"])
    torch.manual_seed(seed)
    z = tr.x[tr.ok]
    mu = z.mean(0)
    sd = z.std(0).clip(0.17)

    def tensors(v):
        return tuple(map(T, [(v.x - mu) / sd, v.y, v.c, v.w, v.ok]))

    a = tensors(tr)
    d = tensors(dv)
    model = nn.Sequential(
        nn.Linear(128, 48), nn.SiLU(), nn.Linear(48, 24), nn.SiLU(), nn.Linear(24, 16)
    ).to(device)
    opt = torch.optim.AdamW(model.parameters(), lr=0.0027, weight_decay=0.034)

    def loss(x, y, c, w, ok, noise=False):
        pred = model(x + torch.randn_like(x) * 0.025 if noise else x)
        raw = pred[:, :, 0]
        pr = pred[:, :, 1:].sigmoid()
        val = ((pr - y) * c[:, None]).sum(-1)
        truth = (y * c[:, None]).sum(-1)

        def diff(z):
            return z - z[:, :1]

        error = diff(raw - truth)
        pair = diff(val)
        aux = F.binary_cross_entropy_with_logits(pred[:, :, 1:], y, reduction="none")
        b = aux.mean(2) + 0.21 * aux[:, :, 10] + 0.08 * aux[:, :, 7] + 0.08 * aux[:, :, 1]
        e = (
            b
            + 0.21 * val.square()
            + 1.1 * pair.square()
            + 1.15 * error.square()
            + 0.05 * raw[:, 0:1].square()
        )
        e = e + 1.7 * diff(pr - y).square().mean(2) + 0.23 * diff(pr - y)[:, :, 10].square()
        return (((e * ok).sum(1) / ok.sum(1)) * w).mean()

    best = 100.0
    hist = []
    for ep in range(steps):
        opt.param_groups[0]["lr"] = 0.003 * (0.13 + 0.87 * (1 - ep / steps) ** 1.45)
        for ix in torch.randperm(len(tr.h), device=device).split(320):
            opt.zero_grad(set_to_none=True)
            l = loss(*(u[ix] for u in a), noise=True)
            l.backward()
            torch.nn.utils.clip_grad_norm_(model.parameters(), 1.25)
            opt.step()
        with torch.no_grad():
            error = loss(*d).item()
            hist.append(error)
            if error < best:
                best = error
                state = fold_normalization(model, mu, sd)
                at = ep + 1

    BUILD.mkdir(exist_ok=True)
    out = BUILD / "support.npz"
    np.savez_compressed(out, **state)
    stats = dict(
        train=tr.src,
        dev=dv.src,
        hash=sha(out),
        roots=len(tr.h),
        choices=int(tr.ok.sum()),
        dev_roots=len(dv.h),
        seed=seed,
        history=hist,
        best_epoch=at,
        device=device,
    )
    out.with_suffix(".json").write_text(json.dumps(stats, indent=2) + "\n")
    print(
        f"{out}  {len(tr.h)} train / {len(dv.h)} dev  best epoch {at}  dev loss {best:.6f}  {device}"
    )


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--epochs", type=int, default=30)
    ap.add_argument("--seed", type=int, default=META["seed"])
    ap.add_argument(
        "--extra",
        action="append",
        type=Path,
        default=[],
        help="additional independent sampler shard",
    )
    args = ap.parse_args()
    if not __debug__:
        ap.error("run without -O")
    if args.epochs <= 0:
        ap.error("epochs must be positive")
    torch.set_num_threads(1)
    train([*META["train"], *args.extra], list(META["dev"]), args.seed, args.epochs)
