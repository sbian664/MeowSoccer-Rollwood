import collections, re

token = re.compile(
    r"""(?:u8|U|L|u)?"(?:\\.|[^"\\])*"|(?:u8|U|L|u)?'(?:\\.|[^'\\])*'|0[xX][0-9a-fA-F]+(?:\.[0-9a-fA-F]*)?(?:[pP][+-]?\d+)?[uflULF]*|(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?[fFlLuU]*|[^\d\W]\w*|\s+|<<=|>>=|->\*|::|->|&&|\|\||\+\+|--|<<|>>|==|!=|>=|<=|\.\*|\+=|-=|\*=|/=|%=|\|=|\^=|&=|\.\.\.|."""
)


def curves(s):
    lines = s.split("\n")
    defs = {}
    body = []
    cont = False
    for i, line in enumerate(lines):
        m = re.fullmatch(r"#define (\w) (.+)", line)
        if m:
            defs[m[1]] = m[2]
        elif not (line.startswith("#") or cont) and '"' not in line and "'" not in line:
            a = token.findall(line)
            assert "".join(a) == line
            body.append((i, a))
        cont = line.rstrip().endswith("\\")
    return lines, body, defs


def digits(u):
    if "." not in u:
        return u
    if re.fullmatch(r"0+\.\d+([fF])?", u):
        u = u[u.index(".") :]
    if re.fullmatch(r"\d+\.0+([fF])?", u):
        u = re.sub(r"(?<=\.)0+", "", u)
    return u


def recode(s, rounds=4):
    lines, body, defs = curves(s)
    data = []
    for n, arr in body:
        data.append([digits(v) for v in arr])
    lex = iter(chr(i) for i in range(0x7800, 0x9000) if chr(i) not in s)
    new = {}
    lengths = []

    def ident(a):
        return a[0].isalnum() or a[0] == "_"

    for loop in range(rounds):
        uses = collections.defaultdict(list)
        for j, row in enumerate(data):
            ln = len(row)
            for i, t in enumerate(row):
                if t.isspace() or (i and (row[i - 1][-1].isalnum() or row[i - 1][-1] == "_")):
                    continue
                if i and row[i - 1].endswith(".") and len(row[i - 1]) > 1:
                    continue
                if i and row[i - 1] == "." and i >= 2 and row[i - 2][-1].isdigit():
                    continue
                v = ""
                for b in range(i, min(i + 14, ln)):
                    q = row[b]
                    v += q
                    if len(v) > 36:
                        break
                    if q.isspace() or len(v) < 3 or (b + 1 < ln and ident(row[b + 1])):
                        continue
                    uses[v].append((j, i, b + 1))
        busy = [bytearray(len(row) + 1) for row in data]
        fail = collections.defaultdict(list)

        def value(v, m):
            return (len(v) - 1) * m - len(v) - 11

        for v in sorted(
            (k for k in uses if value(k, len(uses[k])) > 0),
            key=lambda k: (-value(k, len(uses[k])), k),
        ):
            hits = []
            last = None
            for j, i, b in uses[v]:
                if any(busy[j][i : b + 1]) or (last and last[0] == j and i <= last[1]):
                    continue
                hits.append((j, i, b))
                last = j, b
            if value(v, len(hits)) <= 0:
                continue
            key = next(lex)
            new[key] = v
            for j, i, b in hits:
                busy[j][i : b + 1] = bytes([1]) * (b + 1 - i)
                fail[j].append((i, b, key))
        if not fail:
            break
        for j, chosen in fail.items():
            before = "".join(data[j])
            for i, b, k in sorted(chosen, reverse=True):
                data[j][i:b] = [k]
            rev = {k: new[k] for _, _, k in chosen}
            assert "".join(rev.get(v, v) for v in data[j]) == before
            assert token.findall("".join(data[j])) == data[j]
        lengths.append(len(new))
    for (n, _), a in zip(body, data):
        lines[n] = "".join(a)
    idx = next(i for i, u in enumerate(lines) if u.startswith("#define "))
    lines[idx:idx] = ["#define " + k + " " + v for k, v in new.items()]
    r = "\n".join(lines)
    print("phrases", lengths, len(s) - len(r), flush=True)
    return r
