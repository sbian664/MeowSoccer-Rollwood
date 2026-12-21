"""Token-preserving reductions specialized for the deployed six network groups."""

import collections, re, string
from collections import Counter
from scan import D, ENGINE
from symbols import token, symbols, compress, fmt
from layout import fold
from packing import alias
import tensors
from encode import encode


def one(s, a, b):
    assert s.count(a) == 1, a[:70]
    return s.replace(a, b)


def networks(s):
    pat = r"namespace (\w+)\s*\{\s*((?:static const Tensor<[^\n]+\n)+)inline void infer\(const float\*x,float\*y\)\{\n(.*?)\n\}\n\}"
    nets = {}

    def merge(m):
        name = m[1]
        dims = []
        params = []
        for j, l in enumerate(tensors.pattern.finditer(m[2])):
            a, b = int(l[2]), int(l[3])
            if j:
                assert dims[-1] == a
            else:
                dims.append(a)
            dims.append(b)
            params.append('U"' + l[4] + '"')
            assert "layer%d.run<%s>" % (j, "true" if j else "false") in m[3]
        assert m[3].count(".run<") == len(params) and name not in nets
        nets[name] = dims
        return (
            "static const Network<"
            + ",".join(map(str, dims))
            + "> neural_"
            + name
            + "(\n"
            + ",\n".join(params)
            + ");"
        )

    s = re.sub(pat, merge, s, flags=re.S)
    assert set(nets) == set("mode0 keeper32 keeper31 readNet teamValue value".split()), nets
    for n in nets:
        s = s.replace(n + "::infer(", "neural_" + n + ".infer(").replace(
            n + "::infer", "dispatch<neural_" + n + ">"
        )
    s = one(
        s, "namespace pin{\nstruct Q{", (D / "trunk.inc").read_text() + "namespace pin{\nstruct Q{"
    )
    return s


def pack(s):
    encoded = s
    short, m = compress(fmt(encoded), 0)
    z, aliases = alias(fold(short))
    standard = set(symbols((D / "team.inc").read_text() + (ENGINE / "soccer.hpp").read_text()))
    numbers = Counter(symbols(z))
    # Every rename is exactly invertible on nonliteral tokens.
    # Free private single-character identifiers by symmetric exchange with the most frequent pairs.
    # Exclude e, f and string literal prefixes as well as any names used in the ABI.
    fixed = standard | set("Uuef")
    letters = sorted(
        [v for v in string.ascii_uppercase + "lo" if v not in fixed and numbers[v] < 64],
        key=lambda v: (numbers[v], v),
    )
    pool = set(aliases.values()) | set(m.values())
    eligible = sorted((k for k in pool if k not in standard), key=lambda t: (-numbers[t], t))
    ren = {}
    for k, v in zip(eligible, letters):
        if numbers[k] <= numbers[v]:
            continue
        ren[k] = v
        if numbers[v]:
            ren[v] = k

    def change(text, d):
        return token.sub(lambda m: d.get(m[0], m[0]), text)

    result = change(z, ren)
    assert change(result, {v: k for k, v in ren.items()}) == z
    # Only whole floating literals. No string, exponent or suffix can be changed.
    names = set(symbols(result)) | standard
    free = (a + b for a in "XWV" for b in string.ascii_letters if a + b not in names)
    macros = {
        k: next(free)
        for k in (
            "4000.",
            "3000.",
            "12000.",
            "11700.",
            "6000.",
            "800.",
            "500.",
            "300.",
            "600.",
            "450.",
        )
    }
    scan = re.compile(
        r'"(?:\\.|[^"\\])*"|(?<![\w.])(?:' + "|".join(map(re.escape, macros)) + r")(?![\w.])",
        re.ASCII,
    )
    new = scan.sub(lambda m: macros.get(m[0], m[0]), result)
    assert change(new, {v: k for k, v in macros.items()}) == result
    idx = new.index("#define ")
    result = (
        new[:idx] + "".join("#define " + v + " " + k + "\n" for k, v in macros.items()) + new[idx:]
    )
    return result, set(m.values()) | set(aliases.values()) | set({**ren, **macros}.values())


def squeeze(source, limit=241000):
    z, renamed = pack(source)
    private = renamed - set(
        symbols((ENGINE / "soccer.hpp").read_text() + (D / "team.inc").read_text())
    )
    counts = collections.Counter(symbols(z))
    seq = sorted(
        (k for k in private if len(k) == 2 and counts[k] > 1), key=lambda k: (-counts[k], k)
    )
    table = {}
    cost = len(z)
    for k in seq:
        if cost <= limit:
            break
        table[k] = chr(0x4E00 + len(table))
        cost -= counts[k]
    out = token.sub(lambda m: table.get(m[0], m[0]), z)
    inv = {v: k for k, v in table.items()}
    rx = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b\w+\b')
    assert rx.sub(lambda m: inv.get(m[0], m[0]), out) == z and len(out) == cost
    return out


def compact20(s):
    c = squeeze(networks(encode(s, 16)))
    # Whole-token shortening of the already introduced private preprocessor names.
    rx = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b\w+\b')
    found = Counter(rx.findall(c))
    keys = {k for k in re.findall(r"^#define ([A-Za-z][a-zA-Z0-9]) ", c, re.M) if found[k] > 1}
    sub = {k: chr(0x6600 + i) for i, k in enumerate(sorted(keys, key=lambda v: (-found[v], v)))}
    out = rx.sub(lambda m: sub.get(m[0], m[0]), c)
    inv = {v: k for k, v in sub.items()}
    assert rx.sub(lambda m: inv.get(m[0], m[0]), out) == c
    return out


def quote_safe(src):
    s = re.sub(r"(?<=\d)\.(?=[eE][+-]?\d)", "", src)
    packed = compact20(s)
    lines = []
    packed = re.sub(r"(?m)[ \t]+(?=\\$)", "", packed)
    for row in packed.split("\n"):
        if (
            lines
            and not lines[-1].startswith("#")
            and not row.startswith("#")
            and lines[-1][-1:] in (";", ",", "{", "}")
            and len(lines[-1]) + len(row) < 2400
            and '"' not in row + lines[-1]
            and (len(lines) < 2 or not lines[-2].endswith("\\"))
            and not row.endswith("\\")
        ):
            lines[-1] += row
        else:
            lines.append(row)
    z = "\n".join(lines)
    assert z.replace("\n", "") == packed.replace("\n", "")

    def trans(txt, old, new):
        rx = re.compile(r'"(?:\\.|[^"\\])*"|\b' + re.escape(old) + r"\b")
        return "\n".join(
            line if line.startswith("#") else rx.sub(lambda m: new if m[0] == old else m[0], line)
            for line in txt.split("\n")
        )

    a = trans(z, "if", "路")
    assert trans(a, "路", "if") == z
    i = a.index("#define ")
    return a[:i] + "#define 路 if\n" + a[i:]


def short(s):
    # Safe whole-private renaming after alias expansion. Guard symbols defined by the simulator.
    rx = re.compile(r'"(?:\\.|[^"\\])*"|\b\w+\b')
    headers = (ENGINE / "soccer.hpp").read_text() + (D / "team.inc").read_text()
    fixed = set(rx.findall(headers)) | set("if do of or is in on eq to u8 __ __x86_64__".split())
    fixed.update(
        "Action Config Game Wall abs array atan2 ceil clamp clock clock_t copy copy_n cos exp fflush fgets fill fill_n floor hypot i64 is_same_v isqrt llround lower_bound lround make_walls max max_element memcpy min min_element printf round scanf sin size_t sort sqrt sscanf stable_sort tanh trunc uint32_t uint64_t upper_bound wall_collide".split()
    )
    fixed.update(re.findall(r"(?:^|\n)#define\s+(\w+)", s))
    free = iter(chr(i) for i in range(0x7000, 0x7500) if chr(i) not in s)
    freq = collections.Counter(t for t in rx.findall(s) if re.fullmatch(r"[a-zA-Z]\w", t, re.ASCII))
    keys = {k: next(free) for k, n in freq.items() if k not in fixed and n > 1}
    sub = lambda s, key: rx.sub(lambda m: key.get(m[0], m[0]), s)
    a = sub(s, keys)
    assert sub(a, {v: k for k, v in keys.items()}) == s
    return a
