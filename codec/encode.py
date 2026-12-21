"""Lossless rANS carrier with mixed radix and reversible channel prediction."""

from scan import D, co, fit, np
from route import route, replace_route
from predict import split, transform, step, delta

BASE = 1100000
LIM = 65536


def symbol(n):
    if n < 51456:
        return chr(11264 + n + 2048 * (n >= 44032))
    q, r = divmod(n - 51456, 65534)
    return chr(65536 * (q + 1) + r)


def word(v):
    n = ord(v)
    if n < 65536:
        return n - 11264 - 2048 * (n >= 57344)
    return n - 65536 + 51456 - 2 * ((n - 65536) >> 16)


def frequencies(hist):
    # Allocate only to live symbols. Minimize empirical cross entropy by marginal gain.
    a = hist.astype("f8")
    f = np.maximum(np.rint(4096 * a / np.maximum(a.sum(1, keepdims=True), 1)), a > 0).astype("i4")
    for x, y in zip(a, f):
        if not y.any():
            y[0] = 4096
        while y.sum() < 4096:
            y[np.argmax(x * np.log1p(1 / np.maximum(y, 1)))] += 1
        while y.sum() > 4096:
            y[np.argmin(np.where(y > 1, x * np.log(y / np.maximum(1, y - 1) + 1e-300), 1e30))] -= 1
    return f


class Stream:
    def __init__(self, f=None):
        self.events = []
        self.f = f
        if f is not None:
            self.c = f.cumsum(1) - f

    def bits(self, v, k):
        assert 0 <= v < 1 << k and k <= 16
        self.events.append((int(v), 1, int(k)))

    def put(self, i, x):
        self.events.append((int(self.c[i, x]), int(self.f[i, x]), 12))

    def finish(self):
        state = LIM
        out = []
        for v, n, k in reversed(self.events):
            if state >= ((LIM >> k) * BASE) * n:
                state, r = divmod(state, BASE)
                out.append(symbol(r))
            state = (state // n << k) + state % n + v
        return 'U"' + symbol(state // BASE) + symbol(state % BASE) + "".join(reversed(out)) + '"'


class Reader:
    def __init__(self, s):
        self.it = iter(s[2:-1])
        self.x = word(next(self.it)) * BASE + word(next(self.it))

    def fill(self):
        if self.x < LIM:
            self.x = self.x * BASE + word(next(self.it))

    def bits(self, k):
        n = self.x & ((1 << k) - 1)
        self.x >>= k
        self.fill()
        return n

    def pop(self, book):
        v = self.x & 4095
        k = 0
        while v >= book[k + 1]:
            k += 1
        self.x = (self.x >> 12) * (book[k + 1] - book[k]) + v - book[k]
        self.fill()
        return k

    def end(self):
        assert self.x == LIM and next(self.it, None) is None


def make_book(f):
    out = Stream()
    for n in f.ravel().tolist():
        k = (n + 1).bit_length() - 1
        for _ in range(k):
            out.bits(1, 1)
        out.bits(0, 1)
        out.bits(n + 1 - (1 << k), k)
    s = out.finish()
    r = Reader(s)
    cdf = []
    for row in f:
        c = [0]
        for a in row:
            k = 0
            while r.bits(1):
                k += 1
            val = (1 << k) + r.bits(k) - 1
            assert val == a
            c.append(c[-1] + val)
        assert c[-1] == 4096
        cdf.append(c)
    r.end()
    return s, cdf


def power(n, bias):
    v = (n >> 23) & (255 if bias else 511)
    return v - 96 if 96 <= v < 160 else 64


def floatHist(rows, values):
    z = np.zeros((3, 65), dtype="i4")
    for n in values:
        z[2, power(n, True)] += 1
    for u, h in rows:
        b = u.shape[1]
        for i, v in enumerate(np.frombuffer(h, "<u4").tolist()):
            z[int(i >= b), power(v, i < b)] += 1
    return z


def put_float(s, n, group, bits=23):
    e = power(n, group != 33)
    s.put(group, e)
    if e == 64:
        s.bits(n >> 23, 9)
    elif group != 33:
        s.bits(n >> 31, 1)
    v = (n & 0x7FFFFF) >> (23 - bits)
    s.bits(v >> 7, bits - 7)
    s.bits(v & 127, 7)


def get_float(r, cdf, group, bits=23):
    e = r.pop(cdf[group])
    if e == 64:
        e = r.bits(9)
    else:
        e += 96 + ((r.bits(1) << 8) if group != 33 else 0)
    return (e << 23) | (((r.bits(bits - 7) << 7) + r.bits(7)) << (23 - bits))


def encode_one(f, h, u, seq, rg, cg):
    a, b = u.shape
    s = Stream(f)
    for i, n in enumerate(np.frombuffer(h, "<u4").tolist()):
        put_float(s, n, 32 + int(i >= b))
    for k in rg:
        s.bits(k, 2)
    for k in cg:
        s.bits(k, 3)
    cls = (rg[:, None] * 8 + cg[None, :]).ravel()
    x = split(u).ravel()
    y = np.abs(x) // 2
    positions = s.c[cls, y].tolist()
    freq = f[cls, y].tolist()
    for n, p, m in zip(x.tolist(), positions, freq):
        s.events.append((p, m, 12))
        s.events.append((n & 1, 1, 1))
        if n:
            s.events.append((int(n < 0), 1, 1))
    for d, ops in reversed(seq):
        s.bits(bool(ops), 1)
        if not ops:
            continue
        length = u.shape[d]
        table = {i: (j, k) for i, j, k in ops}
        for i in range(length):
            s.bits(i in table, 1)
            if i in table:
                j, k = table[i]
                assert j < i and -16 <= k <= 16 and k
                s.bits(j, (length - 1).bit_length())
                s.bits(k + 16 - (k > 0), 5)
    return s.finish()


def decode_one(cdf, s, a, b):
    r = Reader(s)
    header = bytearray()
    for i in range(b * 2):
        v = get_float(r, cdf, 32 + int(i >= b))
        header.extend(v.to_bytes(4, "little"))
    rg = [r.bits(2) for _ in range(a)]
    cg = [r.bits(3) for _ in range(b)]
    x = []
    for i in rg:
        for j in cg:
            n = r.pop(cdf[8 * i + j]) * 2 + r.bits(1)
            x.append(-n if n and r.bits(1) else n)
    x = np.array(x, "i4").reshape(a, b)
    for y in (x, x.T):
        if r.bits(1):
            for i in range(len(y)):
                if r.bits(1):
                    p = r.bits((len(y) - 1).bit_length())
                    t = r.bits(5) - 16
                    assert p < i
                    y[i] = delta(y[i] + step(y[p], t + (t >= 0)))
    r.end()
    return bytes(header) + x.astype("i1").tobytes()


def encode(src, precision=28):
    net = route(src, precision)
    rows = co.arrays(src)
    pred, meta, tagbits = transform(rows, (1, 0), 1.55, 2)
    hist, row, col = fit(pred)
    f = frequencies(np.vstack((hist, floatHist(rows, net["values"] if net else []))))
    table, cdf = make_book(f)
    ni = nj = index = nbytes = nchars = 0

    def emit(m):
        nonlocal ni, nj, index, nbytes, nchars
        u, h = pred[index]
        a, b = u.shape
        word = encode_one(f, h, u, meta[index], row[ni : ni + a], col[nj : nj + b])
        recovered = decode_one(cdf, word, a, b)
        assert recovered == co.unpack(m[4], (8 + a) * b).tobytes()
        index += 1
        ni += a
        nj += b
        nbytes += len(recovered)
        nchars += len(word) - 3
        return m[1] + word[2:-1] + m[5]

    s = co.pattern.sub(emit, src)
    assert index == len(rows) and ni == len(row) and nj == len(col)
    print("decoded", index, nbytes, "bytes; chars", nchars, "+ table", len(table) - 3, flush=True)
    if net:
        q = Stream(f)
        bits = net["bits"] - 5
        for n in net["values"]:
            put_float(q, n, 34, bits)
        word = q.finish()
        r = Reader(word)
        assert all(get_float(r, cdf, 34, bits) == n for n in net["values"])
        r.end()
        print("route", net["bits"], len(word) - 3, net["error"], flush=True)
        s = replace_route(s, net, word)
    a = s.index("template<int A,int B>struct Tensor{")
    i = s.index("TensorBytes r{src};", a)
    j = s.index("template<bool R>inline void run", i)
    decoder = (D / "decoder.inc").read_text().replace("TABLE", table)
    return s[:a] + decoder + "\n" + s[a:i] + "readWeights(src,w,b,A,B);\n}\n" + s[j:]
