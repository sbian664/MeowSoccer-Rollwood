import re, collections, string
from pathlib import Path


def compact(code):
    # Only remove blanks next to delimiters. Preserve all literals, directives and compound operators.
    out = []
    for line in code.splitlines():
        s = line.strip()
        if not s or s.startswith("//"):
            continue
        if not s.startswith("#") and '"' not in s and "'" not in s:
            s = re.sub(r"\s*([;,{}()\[\]])\s*", r"\1", s)
            s = re.sub(r"\s+(?=[=!*/%&|<>+?:-])|(?<=[=!?*/%&|<>+:-])\s+", lambda m: keep(s, m), s)
        out.append(s)
    return "\n".join(out) + "\n"


def keep(s, m):
    x = s[m.start() - 1 : m.start()]
    y = s[m.end() : m.end() + 1]
    if x + y in [
        "--",
        "++",
        "+=",
        "-=",
        "*=",
        "/=",
        "/*",
        "//",
        "*/",
        "->",
        "::",
        "<<",
        ">>",
        ">=",
        "<=",
        "&&",
        "||",
        "==",
        "!=",
        "^=",
        "%=",
        ".*",
        "&=",
        "|=",
        "<:",
        ":>",
        "<%",
        "%>",
    ]:
        return " "
    if x + y in ["e-", "E-", "e+", "E+"] and m.start() > 1 and s[m.start() - 2].isdigit():
        return " "
    return ""


def fmt(s):
    s = (
        "\n".join(a.strip() for a in s.split("\n") if a.strip() and not a.strip().startswith("//"))
        + "\n"
    )
    s = "\n".join(
        re.sub(", +", ",", line)
        if '"' not in line and "'" not in line and not line.startswith("#")
        else line
        for line in s.split("\n")
    )
    return compact(s)


# Fixed private-symbol compression. Preserve C++ keywords, external interfaces, string/data and all identifiers in headers.
token = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b[A-Za-z_]\w*\b', re.ASCII)


def symbols(s):
    return [t for t in token.findall(s) if t[:1] not in "\"'"]


def compress(s, limit=261800):
    fixed = set(
        symbols(
            (Path(__file__).resolve().parents[1] / "engine/soccer.hpp").read_text()
            + "\n"
            + (Path(__file__).with_name("team.inc")).read_text()
        )
    )
    fixed.add("CLOCKS_PER_SEC")
    fixed.update("stdin stdout stderr EOF char16_t char8_t size_t FILE int64_t uint32_t".split())
    fixed.update(t for t in symbols(s) if re.fullmatch("[eE][0-9]+", t))
    fixed.update(
        "data begin end operator size empty fill back push_back emplace_back reserve at clear".split()
    )
    fixed.update(
        "asm auto bool break case catch char char32_t class constexpr const continue default delete do double else enum extern false float for friend goto if inline int long mutable namespace new noexcept nullptr operator private protected public register return short signed sizeof static static_assert struct switch template this throw true try typedef typename union unsigned using void volatile while alignas alignof and or not xor reinterpret_cast static_cast const_cast dynamic_cast decltype target control phase main expandRice decodeByte std soccer attack".split()
    )
    fixed.update(re.findall(r"(?:std|soccer)::([a-zA-Z_]\w*)", s))
    fixed.update(t for l in s.splitlines() if l.startswith("#") for t in symbols(l))
    counts = collections.Counter(symbols(s))
    prior = set(counts) | fixed
    choices = (
        x + y
        for x in string.ascii_uppercase
        for y in string.ascii_letters + string.digits
        if x + y not in prior
    )
    cost = lambda t: (len(t) - 2) * counts[t]
    table = {}
    need = len(s) - limit
    for k in sorted(counts, key=cost, reverse=True):
        if need <= 0 or cost(k) <= 0:
            break
        if k in fixed or k.startswith("_"):
            continue
        table[k] = next(choices)
        need -= cost(k)

    def sub(text, d):
        return token.sub(lambda m: d.get(m[0], m[0]), text)

    short = sub(s, table)
    assert sub(short, {v: k for k, v in table.items()}) == s
    return short, table
