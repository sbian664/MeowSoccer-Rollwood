import re
from pathlib import Path
from symbols import token
from symbols import symbols


def alias(code):
    import string

    # Apply only to standard specifiers and complete library names, never to data.
    offered = [
        "std::min",
        "std::max",
        "std::abs",
        "std::sqrt",
        "std::round",
        "std::clamp",
        "std::exp",
        "std::hypot",
        "std::copy_n",
        "std::lround",
        "std::is_same_v",
        "std::fill_n",
        "std::uint32_t",
        "std::memcpy",
        "std::array",
        "static_cast",
        "constexpr",
        "alignas",
        "double",
        "return",
        "const",
        "inline",
        "static",
        "int",
        "float",
        "namespace",
        "auto",
        "bool",
        "false",
        "true",
        "unsigned",
        "template",
        "struct",
        "using",
        "continue",
        "break",
        "else",
        "while",
        "sizeof",
        "switch",
        "typename",
        "public",
        "nullptr",
        "__attribute__",
    ]
    offered += "Frame for left next goal scoreDiff void soccer score target control long kicks action state walls phase operator out team add class begin explicit char32_t Memory end step hit".split()
    taken = set(
        symbols(
            code
            + (Path(__file__).resolve().parents[1] / "engine/soccer.hpp").read_text()
            + (Path(__file__).with_name("team.inc")).read_text()
        )
    )
    names = (
        i + j for i in "ZYXWV" for j in string.ascii_letters + string.digits if i + j not in taken
    )
    table = {x: next(names) for x in offered if code.count(x) * (len(x) - 2) > len(x) + 12}
    words = re.compile(
        r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|\b(?:' + "|".join(map(re.escape, table)) + r")\b",
        re.ASCII,
    )
    s = words.sub(lambda m: table.get(m[0], m[0]), code)
    reverse = {v: k for k, v in table.items()}
    assert token.sub(lambda m: reverse.get(m[0], m[0]), s) == code
    marker = "namespace attack{"
    x = code.index(marker)
    head = code[:x]
    assert s.startswith(head)
    s = head + "".join("#define " + v + " " + k + "\n" for k, v in table.items()) + s[x:]
    return s, table
