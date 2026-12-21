"""Fit channel classes for the shared MS9 rANS model."""

from pathlib import Path
import numpy as np
import tensors as co  # noqa: F401 (shared tensor codec)

D = Path(__file__).resolve().parent
ENGINE = D.parent / "engine"


def fit(raw):
    """Alternate row and column class assignment with a shared multinomial code."""
    w = np.concatenate([u.ravel() for u, h in raw])
    mg = (w + 1) // 2
    x = mg >> 1
    p, q, width, niter = 4, 8, 65, 12
    fi = []
    fo = []
    i = j = 0
    for u, h in raw:
        a, b = u.shape
        fi.append(np.repeat(np.arange(a, dtype="i4") + i, b))
        fo.append(np.tile(np.arange(b, dtype="i4") + j, a))
        i += a
        j += b
    fi = np.concatenate(fi)
    fo = np.concatenate(fo)

    def groups(x, dim):
        return np.searchsorted(np.percentile(x, np.arange(1, dim) * 100 / dim), x).astype("i4")

    u = np.concatenate([v.mean(1) / (v.mean() + 0.01) ** 0.75 for v, h in raw])
    v = np.concatenate([v.mean(0) for v, h in raw])
    row = groups(u, p)
    col = groups(v, q)

    def book(r, c):
        return np.bincount((r[fi] * q + c[fo]) * width + x, minlength=width * p * q).reshape(
            p, q, width
        )

    prev = 1e50
    for it in range(niter):
        hist = book(row, col)
        prob = hist + 0.33
        cost = -np.log2(prob / prob.sum(2, keepdims=True))
        val = (cost * hist).sum()
        if prev - val < 5:
            break
        prev = val
        if p > 1:
            row = np.argmin(
                [np.bincount(fi, weights=cost[k, col[fo], x]) for k in range(p)], axis=0
            ).astype("i4")
        hist = book(row, col)
        prob = hist + 0.33
        cost = -np.log2(prob / prob.sum(2, keepdims=True))
        if q > 1:
            col = np.argmin(
                [np.bincount(fo, weights=cost[row[fi], k, x]) for k in range(q)], axis=0
            ).astype("i4")
    hist = book(row, col).reshape(p * q, width)
    return hist, row, col
