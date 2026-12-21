"""The development format stores per-output bias, scale, then row-major int8."""

import re
import numpy as np


def pack(b):
    rem = n = 0
    out = []

    def sym(a):
        return chr(65536 + a if a % 65536 < 65534 else 0x5200 + 2 * (a // 65536) + (a & 1))

    for x in b:
        rem = (rem << 8) + x
        n += 8
        if n >= 20:
            n -= 20
            out.append(sym(rem >> n))
            rem &= (1 << n) - 1
    if n:
        out.append(sym(rem << (20 - n)))
    return 'U"' + "".join(out) + '"'


pattern = re.compile(r'(Tensor<(\d+),\s*(\d+)>\s+\w+\s*\(U")([^"]*)("\))')


def unpack(text, n):
    x = np.array(list(map(ord, text)), dtype="i4")
    z = x - 0x5200
    c = np.where(x >= 65536, x - 65536, ((z >> 1) << 16) | 65534 | (z & 1))
    parts = ((c[:, None] >> np.arange(19, -1, -1)) & 1).astype("u1").ravel()
    assert len(parts) >= 8 * n and len(parts) < 8 * n + 20 and not np.any(parts[n * 8 :])
    return np.packbits(parts[: n * 8])


def arrays(s):
    raw = []
    for m in pattern.finditer(s):
        a, b = map(int, m.group(2, 3))
        v = unpack(m[4], (8 + a) * b)
        x = v[8 * b :].view("i1").astype("i4").reshape(a, b)
        raw.append(((x << 1) ^ (x >> 31), v[: 8 * b].tobytes()))
    return raw


def weights(m):
    a, b = int(m[2]), int(m[3])
    u = unpack(m[4], (a + 8) * b)
    bias, sc = u[: 8 * b].view("<f4").reshape(2, b)
    return u[8 * b :].view("i1").reshape(a, b).astype("f4") * sc, bias
