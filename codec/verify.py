"""Run the C++ decoder and compare every decoded float to the readable player."""

import hashlib, re, subprocess as sp, tempfile
from pathlib import Path
from scan import ENGINE, co, np
from route import route


def check_source(src, original, tag, bits):
    z = sp.check_output(["c++", "-std=c++17", "-E", "-P", "-I", str(ENGINE), src], text=True)
    s = original.read_text()
    a = z.index("A*B],b[B]")
    start = z.rindex("struct ", 0, z.rindex("const char32_t*data", 0, a))
    end = z.index("template<bool R>", a)
    # GCC can print escaped universal character names where Clang retains UTF-8.
    t = re.search(r"template<int A,int B>struct ([^\s{]+)", z[start:a])[1]
    code = ["#include <vector>\n#include <cstdio>\n#include <cstring>\n", z[start:end], "};\n"]
    net = route(s, bits)
    if net:
        near = z.index("34," + str(net["bits"] - 5) + ")", end)
        h = z.rindex("template<", 0, near)
        g = z.index("double ", near)
        name = re.search(r"struct ([^\s{]+)", z[h:near])[1]
        code.extend([z[h:g], "};\n"])
    code.append("int main(){\n")
    literals = re.findall(r'U"([^"]*)"', z[end:])
    raw = re.findall(r'U"([^"]*)"', s)
    assert len(literals) == len(raw)
    expected = bytearray()
    layers = 0
    for m in co.pattern.finditer(s):
        idx = raw.index(m[4])
        u, v = map(int, m.group(2, 3))
        b = co.unpack(m[4], (8 + u) * v)
        sc = b[4 * v : 8 * v].view("<f4")
        w = b[8 * v :].view("i1").reshape(u, v).astype("f4") * sc
        expected.extend(w.tobytes())
        expected.extend(b[: 4 * v].tobytes())
        code.append(
            "{"
            + t
            + "<"
            + str(u)
            + ","
            + str(v)
            + '> model(U"'
            + literals[idx]
            + '");fwrite(model.w,1,sizeof(model.w),stdout);fwrite(model.b,1,sizeof(model.b),stdout);}\n'
        )
        layers += 1
    if net:
        idx = raw.index(net["source"].split('"')[1])
        expected.extend(np.array(net["values"], "<u4").tobytes())
        code.append(
            "{"
            + name
            + '<96,64,32,40> model(U"'
            + literals[idx]
            + '");fwrite(model.w,1,sizeof(model.w),stdout);}\n'
        )
    code.append("}\n")
    with tempfile.TemporaryDirectory() as d:
        exe = Path(d) / "decode"
        p = sp.run(
            ["c++", "-std=c++17", "-O1", "-x", "c++", "-", "-o", exe],
            input="".join(code),
            text=True,
            capture_output=True,
        )
        if p.returncode:
            raise ValueError([a[:130] for a in p.stderr.splitlines() if "error:" in a][:8])
        got = sp.check_output([exe])
        assert got == expected, (
            len(got),
            len(expected),
            next((i for i, (x, y) in enumerate(zip(got, expected)) if x != y), None),
        )
    result = dict(
        layers=layers,
        values=len(got) // 4,
        decoded_sha256=hashlib.sha256(got).hexdigest(),
        route_max_relative_error=net["error"] if net else 0,
    )
    print(tag, result, flush=True)
    return result
