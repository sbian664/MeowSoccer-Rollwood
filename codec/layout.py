def fold(text):
    # Only join statements or braced blocks. Preserve complete strings and preprocessor lines.
    out = []
    macro = False
    prev = True
    for line in text.splitlines():
        keep = macro or line.startswith("#") or '"' in line or "'" in line
        macro = line.endswith("\\")
        if (
            out
            and not prev
            and not keep
            and out[-1][-1:] in (";", "{", "}")
            and not out[-1].startswith("#")
            and len(out[-1]) + len(line) < 1250
        ):
            out[-1] += line
        else:
            out.append(line)
        prev = keep
    c = "\n".join(out) + "\n"
    assert c.replace("\n", "") == text.replace("\n", "")
    return c
