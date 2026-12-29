#!/usr/bin/env python3
"""Compile a C file with the original compiler and list the code of its functions.

    tools/box python3 tools/listing.py build/cg/a.c                       # the game's compiler and flags
    tools/box python3 tools/listing.py build/cg/a.c --area miles          # Watcom 10.0 with the library's flags
    tools/box python3 tools/listing.py build/cg/a.c --flags "-5r -zp1 -j -oaxt" --function Sum

A file that holds only small functions shows what one source form does. In the files of tests/pilot/codegen each
function says what it must give, and `check` (also run by tools/match.py) compares:

    /* CODE: xor edx, edx | mov dword ptr [g_x], edx */     these instructions follow each other in the function
    /* SAME: Other */                                       the same instructions as the function Other of the file
    /* DIFFERS: Other */                                    not the same
    /* AREA: miles */                                       (at the top of the file) compiled as the Miles library
"""
import argparse
import re
import shlex
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / "tools"), str(ROOT / "tools/mapping")]
import capstone                                         # noqa: E402
import omf                                              # noqa: E402
from compile_server import compile_c                    # noqa: E402

AREAS = {"game": ("watcom95b", "-5r -zp1 -j"), "miles": ("watcom100", "-4r -s -zp4")}


def listing(data):
    """{function name: [instruction text]} of the object file DATA."""
    module = omf.parse(data)[0]
    text = next(s for s in module.segments if s.name == "_TEXT")
    index = module.segments.index(text)
    publics = sorted((p.offset, p.name) for p in module.publics if p.segment == index)
    code, names = bytearray(text.data), {}
    for f in text.fixups:
        if f.target_kind == "ext":
            name = re.sub(r"^_|_$", "", f.target)
        else:
            name = module.segments[f.target_index].name
        names[f.offset] = name + (f"+{f.displacement:#x}" if f.displacement else "")
        if f.width == 4 and not f.self_relative:
            code[f.offset:f.offset + 4] = struct.pack("<I", 0x11111111)
    md, out = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32), {}
    for i, (offset, name) in enumerate(publics):
        end = publics[i + 1][0] if i + 1 < len(publics) else len(code)
        lines = out[re.sub(r"^_|_$", "", name)] = []
        for ins in md.disasm(bytes(code[offset:end]), offset):
            operands = ins.op_str
            for at in range(ins.address, ins.address + ins.size):
                if at in names:
                    operands = names[at] if ins.mnemonic in ("call", "jmp") else operands.replace("0x11111111", names[at])
            lines.append(f"{ins.address - offset:4x}  {ins.mnemonic} {operands}".rstrip())
    return out


def whole(data):
    """Like listing(), without addresses, and with each jump to another function followed to that ending."""
    module = omf.parse(data)[0]
    text = next(s for s in module.segments if s.name == "_TEXT")
    starts = {re.sub(r"^_|_$", "", p.name): p.offset for p in module.publics
              if p.segment == module.segments.index(text)}
    lines, at = listing(data), {}
    for name, start in starts.items():
        for line in lines[name]:
            address, _, rest = line.strip().partition("  ")
            at[start + int(address, 16)] = rest
    order, out = sorted(at), {}
    for name, start in starts.items():
        code, i, own = [], order.index(start), len(lines[name])
        for _ in range(own + 40):
            line = at[order[i]]
            target = re.fullmatch(r"jmp (0x[0-9a-f]+|\d+)", line)
            target = int(target[1], 0) if target else None
            if target is not None and i >= order.index(start) + own - 1 and target in at \
                    and not order[order.index(start)] <= target <= order[order.index(start) + own - 1]:
                i = order.index(target)                     # the last jump: an ending that another function holds
                continue
            code.append(re.sub(r"^(j\w+) (?:0x[0-9a-f]+|\d+)$", r"\1", line))
            i += 1
            if line == "ret" or line.startswith(("ret ", "jmp ")) and i >= order.index(start) + own or i >= len(order):
                break
        out[name] = code
    return out


def check(path):
    """The failures of one file of tests/pilot/codegen, and the number of its statements."""
    text = path.read_text()
    area = re.search(r"/\* AREA: (\w+) \*/", text)
    version, flags = AREAS[area[1] if area else "game"]
    data, messages = compile_c(path, version, shlex.split(flags))
    if data is None:
        return [messages.strip()], 0
    code, failures, count = whole(data), [], 0
    for found in re.finditer(r"/\* (CODE|SAME|DIFFERS): (.*?) \*/((?:\s*/\*.*?\*/)*)\s*[^;{(]*?\b(\w+)\s*\(", text, re.DOTALL):
        kind, wanted, name = found[1], " ".join(found[2].split()), found[4]
        kinds = [(kind, wanted)] + [(k, " ".join(w.split())) for k, w in
                                    re.findall(r"/\* (CODE|SAME|DIFFERS): (.*?) \*/", found[3], re.DOTALL)]
        for kind, wanted in kinds:
            count += 1
            if name not in code or (kind != "CODE" and wanted not in code):
                failures.append(f"{name}: no such function")
            elif kind == "CODE":
                parts = [w.strip() for w in wanted.split("|")]
                if not any(code[name][i:i + len(parts)] == parts for i in range(len(code[name]))):
                    failures.append(f"{name}: expected {wanted}\n    got {' | '.join(code[name])}")
            elif (code[name] == code[wanted]) != (kind == "SAME"):
                failures.append(f"{name}: {'not ' if kind == 'SAME' else ''}the same as {wanted}\n"
                                f"    {' | '.join(code[name])}\n    {' | '.join(code[wanted])}")
    return failures, count


def main():
    arguments = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    arguments.add_argument("files", nargs="+", type=Path)
    arguments.add_argument("--area", choices=AREAS, default="game")
    arguments.add_argument("--version")
    arguments.add_argument("--flags")
    arguments.add_argument("--function")
    options = arguments.parse_args()
    version, flags = AREAS[options.area]
    for path in options.files:
        data, messages = compile_c(path, options.version or version, shlex.split(options.flags or flags))
        if messages.strip():
            print(messages.strip())
        for name, lines in (listing(data) if data else {}).items():
            if options.function in (None, name):
                print(f"{name}:", *lines, sep="\n  ")


if __name__ == "__main__":
    main()
