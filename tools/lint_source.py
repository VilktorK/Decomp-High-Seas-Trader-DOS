#!/usr/bin/env python3
"""Find what the source rules forbid (CLAUDE.md, docs/source.md).

    tools/box python3 tools/lint_source.py src/game/parts/p31CCE.c
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RULES = [
    (r"\bgoto\b", "goto without a proven shared exit (docs/codegen.md, Blocks)"),
    (r"^\s*#\s*pragma(?!\s+(off|on)\s*\(\s*check_stack)", "#pragma steers code generation"),
    (r"\blong\b", "long: use int"),
    (r"\b(?:param_\d+|[a-z]{1,3}Var\d+|local_[0-9a-f]+|DAT_[0-9a-f]+|FUN_[0-9a-f]+|sub_[0-9A-F]{5}|undefined\d*|"
     r"in_[A-Z]{2,3}|unaff_\w+|extraout\w*|CONCAT\d+|SUB\d+)\b", "a name of the decompiler or of the map"),
    (r"(?<![\w.])0x0*[0-9A-Fa-f]{5}(?![0-9A-Fa-f])(?<!0xFFFFF)", "a raw address"),
    (r"\*\s*\(\s*[\w ]+\*+\s*\)\s*\(\s*\(\s*(?:unsigned\s+)?char\s*\*\s*\)", "pointer arithmetic that hides the type"),
]
# Only outside the platform layer and the hand-written code of the Miles library.
PORTABLE = [
    (r"\b(?:inp|outp|int386x?|int86x?)\s*\(", "hardware access: use HW_IN, HW_OUT, HW_INT"),
    (r"\b(?:fread|fwrite)\s*\(", "binary file access: use DISK_READ32 and friends"),
    (r"\b0x[Aa]0000\b", "video memory: use VGA_MEMORY"),
    (r"\b_?_?asm\b", "assembly belongs under #ifdef __WATCOMC__ with a C twin"),
]


def strip(text):
    """The source without comments and without the text of strings."""
    blank = lambda m: re.sub(r"[^\n]", " ", m[0])
    text = re.sub(r"/\*.*?\*/|//[^\n]*", blank, text, flags=re.DOTALL)
    return re.sub(r'"(?:\\.|[^"\\\n])*"', '""', text)


def findings(path):
    out = []
    if path.suffix == ".asm":
        lines = path.read_text().split("\n")
        return [f"{path.relative_to(ROOT)}:{n}: a name of the decompiler or of the map" for n, line in enumerate(lines, 1)
                if re.search(r"\b(?:sub_[0-9A-F]{5}|L[0-9A-F]{5}|FUN_[0-9a-f]+|DAT_[0-9a-f]+)\b", line.split(";")[0])]
    rules = RULES + (PORTABLE if {"game", "library"} & set(path.parts) else [])
    text = path.read_text()
    shared = set(re.findall(r"^\s*(\w+):\s*/\* shared exit", text, re.M))
    text = re.sub(r"\bgoto (\w+)(?=;)", lambda m: "     " + m[1] if m[1] in shared else m[0], strip(text))
    for number, line in enumerate(text.split("\n"), 1):
        out += [f"{path.relative_to(ROOT)}:{number}: {why}" for pattern, why in rules if re.search(pattern, line)]
    return out


def run(files):
    found = [f for path in files for f in findings(Path(path).resolve())]
    print("\n".join(found[:60] + [f"{len(found)} findings"]))
    return 1 if found else 0


if __name__ == "__main__":
    sys.exit(run(sys.argv[1:]))
