# Final macro pass from work/live36/spear54/mac54.py. Training imports intentionally omitted.
"""Token-preserving costed macro packing, including the separators at both ends."""

import re, collections
from literals import token
import heapq
from collections import defaultdict, Counter


def reduce(src):
    lines = src.split("\n")
    used = set(src)
    data = []
    idx = []
    for k, l in enumerate(lines):
        if (
            not l
            or l.startswith("#")
            or (k and lines[k - 1].endswith("\\"))
            or '"' in l
            or "'" in l
        ):
            continue
        ts = token.findall(l)
        assert l == "".join(ts)
        data.append(ts)
        idx.append(k)
    names = iter(chr(n) for n in range(0x9001, 0x9FF0) if chr(n) not in used)
    new = {}

    def edge(t):
        return t[-1].isalnum() or t[-1] == "_" or t[-1] == "." and len(t) > 1

    def first(t):
        return t[0].isalnum() or t[0] == "_"

    for step in range(5):
        # Examine repeated phrases in their original lexical contexts.
        counts = Counter()

        def grams(row):
            n = len(row)
            for l, t in enumerate(row):
                if t.isspace():
                    continue
                word = ""
                for r in range(l, min(l + 19, n)):
                    v = row[r]
                    word += v
                    if len(word) > 32:
                        break
                    if len(word) > 2 and not v.isspace():
                        yield l, r + 1, word

        for row in data:
            counts.update(w for l, r, w in grams(row))
        table = {w: [] for w, n in counts.items() if (len(w) - 1) * n > len(w) + 11}
        del counts
        for j, row in enumerate(data):
            for l, r, w in grams(row):
                if w not in table:
                    continue
                lead = l > 0 and edge(row[l - 1])
                trail = r < len(row) and first(row[r])
                gain = len(w) - 1 - lead - trail
                if gain > 0:
                    table[w].append((j, l, r, gain, lead, trail))
        pq = []
        for w, g in table.items():
            cost = len(w) + 11 - sum(x[3] for x in g)
            if cost < 0:
                pq.append((cost, w))
        heapq.heapify(pq)
        plan = defaultdict(list)
        busy = [bytearray(len(v) + 1) for v in data]
        while pq:
            loss, w = heapq.heappop(pq)
            options = []
            j0 = l0 = -1
            for j, l, r, g, a, b in table[w]:
                if j == j0 and l <= l0 or any(busy[j][l : r + 1]):
                    continue
                options.append((j, l, r, g, a, b))
                j0 = j
                l0 = r
            margin = len(w) + 11 - sum(e[3] for e in options)
            if margin >= 0:
                continue
            if margin > loss:
                heapq.heappush(pq, (margin, w))
                continue
            key = next(names)
            new[key] = w
            for j, l, r, g, a, b in options:
                plan[j].append((l, r, key, a, b))
                busy[j][l : r + 1] = b"1" * (r - l + 1)
        if not plan:
            break
        for j, sel in plan.items():
            arr = data[j]
            for l, r, key, a, b in sorted(sel, reverse=True):
                arr[l:r] = ([" "] if a else []) + [key] + ([" "] if b else [])
            txt = "".join(arr)
            assert token.findall(txt) == arr, j
        print(
            "pass",
            step,
            len(new),
            sum(len("".join(row)) for row in data) + sum(len(v) + 11 for v in new.values()),
            flush=True,
        )
    for i, arr in zip(idx, data):
        lines[i] = "".join(arr)
    k = next(i for i, l in enumerate(lines) if l.startswith("#define "))
    lines[k:k] = ["#define " + a + " " + b for a, b in new.items()]
    return "\n".join(lines)


# Keep literal lines separate on all hosts, including the older MinGW toolchain.
def prune(s):
    rows = s.split("\n")
    for _ in range(4):
        defs = {}
        parts = []
        for i, line in enumerate(rows):
            m = re.fullmatch(r"#define (\w) (.+)", line)
            if m:
                defs[m[1]] = (i, m[2])
            seq = token.findall(line)
            assert "".join(seq) == line
            parts.append(seq)
        c = collections.Counter(t for seq in parts for t in seq)
        selected = {
            k: token.findall(val)
            for k, (i, val) in defs.items()
            if c[k] < 200
            and (c[k] - 1) * (len(val) - 1) < len(val) + 11
            and "#" not in val
            and '"' not in val
        }
        if not selected:
            break

        def inline(t):
            if t not in selected:
                return [t]
            return [b for a in selected[t] for b in inline(a)]

        deleted = {defs[k][0] for k in selected}
        lines = []
        for j, seq in enumerate(parts):
            if j in deleted:
                continue
            if not any(t in selected for t in seq):
                lines.append(rows[j])
                continue
            new = [a for t in seq for a in inline(t)]
            joined = "".join(new)
            if token.findall(joined) != new:
                raise RuntimeError(j, rows[j][:50])
            lines.append(joined)
        assert len(lines) < len(rows)
        rows = lines
    output = []
    cont = False
    directive = False
    for line in rows:
        link = bool(
            output
            and not directive
            and not cont
            and not line.startswith("#")
            and not output[-1].startswith("#")
            and len(output[-1]) + len(line) < 2400
            and chr(34) not in output[-1] + line
        )
        if link and token.findall(output[-1] + line) == token.findall(output[-1]) + token.findall(
            line
        ):
            output[-1] += line
        else:
            output.append(line)
        directive = cont or line.startswith("#")
        cont = line.endswith(chr(92))
    return "\n".join(output)
