"""Reversible integer prediction between channels. Decoding only adds small integer vectors."""

import numpy as np


def split(u):
    return ((u + 1) // 2) * (1 - 2 * (u % 2))


def zz(x):
    return np.where(x < 0, -1 - 2 * x, 2 * x)


def delta(x):
    # x is a view, possibly transposed, of already quantized integers.
    return (x + 128) % 256 - 128


def step(x, n):
    return ((x * n + 4 + 2048) // 8) - 256


def axis(x, penalty=1.0, chase=1):
    a, b = x.shape
    if a < 2 or b < 12:
        return x, []
    cost = int(a - 1).bit_length() + 5
    # Fit against full unmodified columns. Index order imposes causality within each pass.
    y = x.astype("f8")
    rms = np.sqrt((y * y).mean(0) + 0.5)
    z = y / np.sqrt(rms)
    yy = z @ z.T
    mass = yy.diagonal() + 1e-9
    alpha = yy / mass
    gain = yy * alpha
    gain[np.triu_indices(a)] = -1
    residual = x.copy()
    best = np.zeros(a, "f8")
    refs = np.zeros((a, 2), "i4")
    for _ in range(chase):
        j = gain.argmax(1)
        q = np.rint(8 * alpha[np.arange(a), j]).clip(-16, 16).astype("i4")
        alt = delta(x - step(x[j], q[:, None]))
        quality = np.log2((np.abs(x) / np.sqrt(rms)).sum(1) + 0.5) - np.log2(
            (np.abs(alt) / np.sqrt(rms)).sum(1) + 0.5
        )
        value = b * quality
        mask = (best < value) & (q != 0) & (j < np.arange(a))
        refs[mask, 0] = j[mask]
        refs[mask, 1] = q[mask]
        best[mask] = value[mask]
        residual[mask] = alt[mask]
        gain[np.arange(a), j] = -1
    mask = best > penalty * cost
    if (best[mask] - cost).sum() < a * penalty:
        return x, []
    residual[~mask] = x[~mask]
    return residual, [(int(k), int(j), int(t)) for k, (j, t) in enumerate(refs) if mask[k]]


def transform(rows, axes=(1, 0), penalty=1.0, chase=1):
    trans = []
    metadata = []
    bits = 0
    for u, h in rows:
        x = split(u)
        seq = []
        for d in axes:
            y, ops = axis(x.T if d else x, penalty, chase)
            x = y.T if d else y
            if ops:
                bits += y.shape[0] + len(ops) * ((int(y.shape[0]) - 1).bit_length() + 5)
            bits += 1
            seq.append((d, ops))
        trans.append((zz(x), h))
        metadata.append(seq)
    return trans, metadata, bits
