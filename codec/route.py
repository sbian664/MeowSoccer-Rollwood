"""Decode the route head and check whether the requested precision is lossless."""

import re, numpy as np
from scan import co


def route(s, precision):
    assert 12 <= precision <= 28
    m = re.search(r'routeNet\(U"([^"]+)"', s)
    if not m:
        return None
    match = re.search(
        r"while\(bits<(\d+)\)\{buf=\(buf<<20\)\|weightWord\(\*s\+\+\);bits\+=20;\}", s
    )
    if match is None:
        raise ValueError("unrecognized route net reader")
    b = int(match[1])
    n = 8420
    blob = co.unpack(m[1], (n * b + 7) // 8)
    raw = np.unpackbits(blob)[: n * b].reshape(n, b) @ (1 << np.arange(b - 1, -1, -1))
    full = raw << (28 - b)
    v = (full & 0x7FFFFFF) | ((full >> 27) << 31) | 0x38000000
    bits = min(b, precision)
    sign = v & 0x80000000
    val = v & 0x7FFFFFFF
    step = 1 << (28 - bits)
    quant = (np.minimum((val + step // 2) // step, 0x3FFFFFFF // step) * step) | sign
    assert bits < b or np.array_equal(quant, v)
    x = v.astype("<u4").view("f4").astype("f8")
    y = quant.astype("<u4").view("f4")
    return dict(
        source=m[0],
        bits=bits,
        values=quant.tolist(),
        error=float(np.max(np.abs(x - y) / np.abs(x))),
    )


def replace_route(s, meta, word):
    s = s.replace(meta["source"], "routeNet(" + word, 1)
    start = s.index("unsigned long long buf=0;int bits=0;", s.index("struct ValueHead{"))
    end = s.index("double eval(float*x,float*cached,int slot)const{", start)
    return (
        s[:start]
        + """WeightReader r(s);
for(float&v:w)v=readFloat(r,34,"""
        + str(meta["bits"] - 5)
        + """);
}
"""
        + s[end:]
    )
