#!/usr/bin/env python3
"""Compile source files and compare them with the original, function by function.

    tools/box python3 tools/match.py src/game/parts/p31CCE.c
    tools/box python3 tools/match.py src/game/parts/p31CCE.c --function 0x32624 --diff 200
    tools/box python3 tools/match.py --area game,library --write --lint
    tools/box python3 tools/match.py tests/pilot/codegen/*.c     # the rules of docs/codegen.md
    tools/box python3 tools/match.py --self-test

A function carries the mark `/* FUNCTION: HST 0x00032624 */`, a variable `/* GLOBAL: HST 0x000B0802 */`.

Results:
    match     the same bytes, and every address operand names the same function, variable, or constant
    tail      the same, apart from an ending that the original shares with a function outside this file
    code      other bytes
    operand   the same bytes, but an operand names something else
    compile   the compiler gave no object, or the object lacks the function
"""
import argparse
import csv
import difflib
import functools
import re
import os
import shlex
import shutil
import struct
import subprocess
import sys
import tempfile
import threading
from pathlib import Path

import capstone
from capstone import x86

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools/mapping"))
sys.path.insert(0, str(ROOT / "tools"))

import omf                                              # noqa: E402
from compile_server import compile_c                    # noqa: E402
from join import joined_text                            # noqa: E402
from image import CODE, DATA, Image                     # noqa: E402

CODE_END = CODE + 0x734CD
CONST_END = 0x971DC
DEFAULT_FLAGS = ("watcom95b", "-5r -ox -zp1 -j")
FUNCTION_MARK = re.compile(r"/\*\s*FUNCTION:\s*HST\s+0x([0-9A-Fa-f]+)\s*\*/")
GLOBAL_MARK = re.compile(r"/\*\s*GLOBAL:\s*HST\s+0x([0-9A-Fa-f]+)\s*\*/")
ASM_FUNCTION_MARK = re.compile(r";\s*FUNCTION:\s*HST\s+0x([0-9A-Fa-f]+)")
ASM_GLOBAL_MARK = re.compile(r";\s*GLOBAL:\s*HST\s+0x([0-9A-Fa-f]+)")
ORDER = ["match", "tail", "operand", "code", "compile"]


def rows(path):
    with path.open(newline="") as file:
        return list(csv.DictReader(file))


def declared_name(text):
    """The name that the declaration at the start of TEXT declares."""
    text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", text, flags=re.DOTALL)
    pointer = re.search(r"\(\s*\*\s*(\w+)", text.split(";")[0].split("{")[0])
    if pointer:
        return pointer[1]
    head = re.split(r"[\[(=;{]", text, maxsplit=1)[0]
    words = re.findall(r"\w+", head)
    return words[-1] if words else None


def assemble(path, *options):
    """(object bytes or None, messages) of one NASM source file."""
    with tempfile.TemporaryDirectory() as folder:
        out = Path(folder) / "out.obj"
        done = subprocess.run(["nasm", "-f", "obj", "-w+all", *options, "-o", str(out), str(path)],
                              capture_output=True, text=True, cwd=ROOT)
        data = out.read_bytes() if done.returncode == 0 else None
    return data, done.stderr


def asm_marks(path, mark):
    """{label: address} of an assembly file: the label or `extern` name on the first code line behind each mark."""
    out, waiting = {}, None
    for line in path.read_text().split("\n"):
        found = mark.search(line)
        if found:
            waiting = int(found[1], 16)
            continue
        if waiting is None:
            continue
        name = re.match(r"\s*(?:(?:extern|global)\s+)?([A-Za-z_]\w*)", line.split(";")[0])
        if name and name[1] not in ("segment", "section"):
            out[name[1]] = waiting
            waiting = None
    return out


def marks(path, mark):
    if path.suffix == ".asm":
        return asm_marks(path, ASM_FUNCTION_MARK if mark is FUNCTION_MARK else ASM_GLOBAL_MARK)
    text = path.read_text()
    return {declared_name(text[m.end():m.end() + 600]): int(m[1], 16) for m in mark.finditer(text)}


class Original:
    """The exe, the rows of the map, and the addresses of all known names."""

    def __init__(self):
        self.image = Image()
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        self.functions = {}             # entry -> (size, pre, part, area, kind)
        behind = []
        for r in rows(ROOT / "data/map/functions.csv"):
            address, size = int(r["address"], 16), int(r["size"])
            if r["kind"] in ("table", "padding", "data"):
                behind.append((address, r["kind"]))
                continue
            tables = [a for a, kind in behind if kind == "table"]
            self.functions[address] = (size, address - tables[0] if tables else 0, r["part"], r["area"], r["kind"])
            behind = []
        self.entries = sorted(self.functions)
        self.runtime = {}
        for r in rows(ROOT / "data/map/runtime.csv"):
            if ":" not in r["name"]:
                self.runtime.setdefault(r["name"].lower(), int(r["address"], 16))
        self.names, self.labels = {}, {}
        for area in ("game", "library", "miles"):
            for r in rows(ROOT / f"data/symbols/{area}.csv"):
                self.names[r["name"]] = int(r["address"], 16)
        for name, address in list(self.names.items()) + list(self.runtime.items()):
            self.labels.setdefault(address, name)

    def disassemble(self, code, address):
        return list(self.md.disasm(code, address))


class Unit:
    """One compiled object and the addresses of its names."""

    def __init__(self, original, module, source_marks, global_marks):
        self.original, self.module = original, module
        self.text = next(s for s in module.segments if s.name == "_TEXT")
        self.index = module.segments.index(self.text)
        self.marked = source_marks              # function name -> address
        self.globals = global_marks
        self.publics = sorted((p.offset, p.name) for p in module.publics if p.segment == self.index)
        self.offsets = {}                       # original address -> offset in this object
        for offset, symbol in self.publics:
            name = self.base(symbol)
            if name in self.marked:
                self.offsets[self.marked[name]] = offset
        self.bases = {}                         # segment name -> original address of its start, for own data

    @staticmethod
    def base(symbol):
        if symbol.endswith("_"):
            return symbol[:-1]
        return symbol[1:] if symbol.startswith("_") else symbol

    def address(self, symbol):
        """The original address of the external or public SYMBOL, or None."""
        name = self.base(symbol)
        for table in (self.marked, self.globals, self.original.names):
            if name in table:
                return table[name]
        return self.original.runtime.get(symbol.lower())

    def code_address(self, offset):
        """The original address that corresponds to OFFSET of our code, through the function that holds it."""
        best = None
        for start, symbol in self.publics:
            if start > offset:
                break
            best = start, symbol
        if best is None:
            if not self.publics:
                return None
            best = self.publics[0]              # constants in front of the first function
        address = self.address(best[1])
        return None if address is None else address + offset - best[0]


class Comparison:
    def __init__(self, unit, entry, name):
        self.unit, self.entry, self.name = unit, entry, name
        self.original = unit.original
        self.status, self.details = "match", []
        self.inline_at = None

    def worse(self, status, detail):
        if ORDER.index(status) > ORDER.index(self.status):
            self.status = status
        if len(self.details) < 12:
            self.details.append(detail)

    def run(self):
        original, unit = self.original, self.unit
        if self.entry not in original.functions:
            self.worse("compile", "the mark names no function of the map")
            return self
        if self.entry not in unit.offsets:
            self.worse("compile", f"the object has no public symbol for {self.name}: is it static or misspelled?")
            return self
        self.size, self.pre = original.functions[self.entry][:2]
        self.offset = unit.offsets[self.entry]
        low, high = self.entry - self.pre, self.entry + self.size
        theirs = original.image.read(low, high - low)
        ours = bytes(unit.text.data[max(0, self.offset - self.pre):self.offset + self.size])
        if self.offset < self.pre:
            self.worse("code", "the switch table in front of the function is missing")
            return self
        self.check_length()
        absolute, relative = {}, {}
        for f in unit.text.fixups:
            if self.offset - self.pre <= f.offset < self.offset + self.size:
                (relative if f.self_relative else absolute)[f.offset - self.offset] = f
        sites = {site - self.entry: fixup for site, fixup in original.image.fixups_in(low, high)}
        a, b = bytearray(theirs), bytearray(ours.ljust(len(theirs), b"\0"))
        for position in set(sites) | set(absolute):
            a[position + self.pre:position + self.pre + 4] = bytes(4)
            b[position + self.pre:position + self.pre + 4] = bytes(4)
        instructions = original.disassemble(theirs[self.pre:], self.entry)
        before = self.status, list(self.details)
        for ins in instructions:
            self.branch(ins, a, b, relative)
        if len(ours) != len(theirs) or a != b:
            first = next((i for i in range(min(len(a), len(b))) if a[i] != b[i]), min(len(ours), len(theirs)))
            if not self.inline_ending(instructions, low + first, a, b) and not self.shared_ending(low + first, a, b):
                self.status, self.details = before      # targets mean nothing in shifted code
                self.worse("code", f"first other byte at 0x{low + first:05X}")
                return self
        if self.inline_at is not None:        # the operands of the inline ending were compared with its target's
            absolute = {position: f for position, f in absolute.items() if position < self.inline_at}
            sites = {position: f for position, f in sites.items() if position < self.inline_at}
        if set(sites) != set(absolute):
            extra = sorted(set(sites) ^ set(absolute))
            self.worse("code", f"address operands differ at 0x{self.entry + extra[0]:05X}")
            return self
        sizes = {}
        for ins in instructions:
            width = next((o.size for o in ins.operands if o.type == x86.X86_OP_MEM), 0)
            for i in range(ins.size):
                sizes[ins.address - self.entry + i] = width
        for position, f in absolute.items():
            self.operand(position, f, sites[position].target, sizes.get(position, 0))
        return self

    def check_length(self):
        """Our function must not go on behind the size of the original."""
        unit, original = self.unit, self.original
        end = self.offset + self.size
        following = next((o for o, _ in unit.publics if o > self.offset), None)
        if following is None:
            if len(unit.text.data) != end:
                self.worse("code", f"our function is {len(unit.text.data) - self.offset} bytes, not {self.size}")
            return
        symbol = next(s for o, s in unit.publics if o == following)
        address = unit.address(symbol)
        pre = original.functions.get(address, (0, 0))[1] if address else 0
        if not 0 <= following - pre - end < max(4, unit.text.align):
            self.worse("code", f"our function is about {following - pre - self.offset} bytes, not {self.size}")

    def branch(self, ins, a, b, relative):
        """Compare the targets of a call or jump that leaves the function, and hide its displacement."""
        if not (ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)) or not ins.operands \
                or ins.operands[0].type != x86.X86_OP_IMM:
            return
        target = ins.operands[0].imm & 0xFFFFFFFF
        inside = self.entry <= target < self.entry + self.size
        width = 1 if ins.size == 2 else 4
        position = ins.address - self.entry + ins.size - width
        at = position + self.pre
        head = at - (ins.size - width)
        if b[head:at] != a[head:at]:
            return                      # another instruction: the byte comparison reports it
        fixup = relative.get(position)
        if inside:
            # A call of the function itself has a fixup and no displacement yet; the linker writes the original's.
            if fixup is not None and fixup.target_kind == "ext":
                named = self.unit.address(fixup.target)
                if named is not None and named + fixup.displacement == target:
                    a[at:at + width] = b[at:at + width] = bytes(width)
            return
        if fixup is not None:
            ours = self.unit.address(fixup.target) if fixup.target_kind == "ext" else None
            if fixup.target_kind == "ext" and ours is None:
                self.worse("operand", f"0x{ins.address:05X}: no address is known for {fixup.target}")
            if ours is not None:
                ours += fixup.displacement
        else:
            value = int.from_bytes(b[at:at + width], "little", signed=True)
            there = self.offset + position + width + value
            ours = self.unit.code_address(there)
        a[at:at + width] = b[at:at + width] = bytes(width)
        if ours == target:
            return
        if target not in self.original.functions and fixup is None and self.same_ending(there, target):
            self.worse("tail", f"0x{ins.address:05X}: jumps into the ending at 0x{target:05X}")
            return
        label = lambda x: "?" if x is None else self.original.labels.get(x, f"0x{x:05X}")
        self.worse("operand", f"0x{ins.address:05X}: {ins.mnemonic} {label(target)}, ours {label(ours)}")

    def ending(self, code, address, targets):
        """The instructions from ADDRESS to the first return or jump, without branch targets, and what each of their
        address operands names. TARGETS maps the position of an address operand in CODE to that address."""
        code = bytearray(code)
        for position in targets:
            code[position:position + 4] = b"\x7f" * len(code[position:position + 4])
        out, length = [], 0
        for ins in self.original.md.disasm(bytes(code), address):
            branch = ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)
            out.append((ins.mnemonic, "" if branch else re.sub(r"0x[0-9a-f]{4,}", "@", ins.op_str)))
            length += ins.size
            if ins.mnemonic in ("ret", "jmp"):
                break
        return out, [targets[p] for p in sorted(targets) if p < length]

    def same_ending(self, offset, target):
        """Whether our code from OFFSET ends the function as the original does from TARGET.

        An ending can jump on to the last part of another ending. Both sides are followed to the return."""
        image, unit = self.original.image, self.unit

        def original_piece(at):
            return image.read(at, 200), {site - at: f.target for site, f in image.fixups_in(at, at + 196)}

        def our_piece(at):
            named = {}
            for f in unit.text.fixups:
                if at <= f.offset < at + 196 and not f.self_relative:
                    if f.target_kind == "ext":
                        address = unit.address(f.target)
                        named[f.offset - at] = None if address is None else (address + f.displacement) & 0xFFFFFFFF
                    elif f.target_kind == "seg" and unit.module.segments[f.target_index].name == "_TEXT":
                        named[f.offset - at] = unit.code_address(f.displacement)
                    else:
                        named[f.offset - at] = None         # a constant of the file: not provable here
            return bytes(unit.text.data[at:at + 200]), named

        def follow(at, piece, size):
            code, operands = [], []
            for _ in range(5):
                raw, named = piece(at)
                part, targets = self.ending(raw, at, named)
                operands += targets
                for ins in self.original.md.disasm(raw, at):
                    if ins.mnemonic in ("ret", "jmp"):
                        break
                else:
                    return code + part, operands
                if ins.mnemonic == "ret" or ins.operands[0].type != x86.X86_OP_IMM \
                        or not size(ins.operands[0].imm) or any(
                            piece is our_piece and f.self_relative and f.offset == ins.address + 1 for f in unit.text.fixups):
                    return code + part, operands
                code += part[:-1]
                at = ins.operands[0].imm
            return code, operands

        theirs = follow(target, original_piece, lambda t: t not in self.original.functions)
        return theirs == follow(offset, our_piece, lambda t: 0 <= t < len(unit.text.data)
                                and not any(o == t for o, _ in unit.publics))

    def inline_ending(self, instructions, address, a, b):
        """The original jumps to an ending outside the file, and our function holds that ending itself."""
        ins = next((i for i in instructions if i.address <= address < i.address + i.size), None)
        if ins is None or ins.mnemonic != "jmp" or ins.operands[0].type != x86.X86_OP_IMM:
            return False
        target = ins.operands[0].imm
        if self.entry <= target < self.entry + self.size or target in self.original.functions:
            return False
        if ins.address + ins.size != self.entry + self.size:
            return False
        at = ins.address - self.entry
        if a[:at + self.pre] != b[:at + self.pre] or not self.same_ending(self.offset + at, target):
            return False
        self.inline_at = at
        self.details = []
        self.status = "tail"
        self.details.append(f"0x{ins.address:05X}: holds the ending of 0x{target:05X} itself")
        return True

    def shared_ending(self, address, a, b):
        """The original holds its ending itself, and our function jumps to the same ending of a neighbour.

        Which of them holds it depends on all functions of the file, so the joined unit settles it."""
        at, data = address - self.entry, self.unit.text.data
        start = self.offset + at
        if at <= 0 or a[:at + self.pre] != b[:at + self.pre] or data[start] not in (0xE9, 0xEB) \
                or any(f.offset == start + 1 for f in self.unit.text.fixups):
            return False
        width = 4 if data[start] == 0xE9 else 1
        there = start + 1 + width + int.from_bytes(data[start + 1:start + 1 + width], "little", signed=True)
        length = 0
        for ins in self.original.md.disasm(self.original.image.read(address, self.size - at), address):
            length += ins.size
            if ins.mnemonic in ("ret", "jmp"):
                break
        following = next((o for o, _ in self.unit.publics if o > self.offset), len(data))
        if at + length != self.size or not 0 <= there < len(data) or following - start - 1 - width > 60 \
                or not self.same_ending(there, address):
            return False
        self.inline_at = at
        self.status, self.details = "tail", [f"0x{address:05X}: jumps to the ending that the original holds here"]
        return True

    def operand(self, position, fixup, target, width):
        unit, original = self.unit, self.original
        where = f"0x{self.entry + position:05X}"
        label = lambda x: original.labels.get(x, f"0x{x:05X}")
        if fixup.target_kind == "ext":
            address = unit.address(fixup.target)
            if address is None:
                self.worse("operand", f"{where}: no address is known for {fixup.target} (original 0x{target:05X})")
            elif (address + fixup.displacement) & 0xFFFFFFFF != target:
                self.worse("operand", f"{where}: {label(target)}, ours {fixup.target}+{fixup.displacement}"
                                      f" = 0x{address + fixup.displacement:05X}")
            return
        segment = unit.module.segments[fixup.target_index] if fixup.target_kind == "seg" else None
        if segment is None:
            self.worse("operand", f"{where}: unexpected group operand {fixup.target}")
            return
        offset = fixup.displacement
        if segment.name == "_TEXT":
            if self.offset - self.pre <= offset < self.offset + self.size:
                ours = self.entry + offset - self.offset
            else:
                ours = unit.code_address(offset)
            if ours != target:
                self.worse("operand", f"{where}: code {label(target)}, ours {ours and label(ours)}")
        elif segment.name in ("CONST", "CONST2"):
            data = bytes(segment.data)
            text = original.image.text(target)
            if width == 0 or text is not None and width not in (4, 8):     # a string: its address is taken
                wanted = original.image.read(target, 4096).split(b"\0", 1)[0] + b"\0"
                if data[offset:offset + len(wanted)] != wanted:
                    mine = data[offset:data.find(b"\0", offset)]
                    self.worse("operand", f"{where}: the string {wanted[:-1][:60]!r}, ours {mine[:60]!r}")
            else:
                size = width or 4
                wanted = original.image.read(target, size)
                if data[offset:offset + size] != wanted:
                    self.worse("operand", f"{where}: the constant {wanted.hex()}, ours {data[offset:offset + size].hex()}")
            if not DATA <= target < CONST_END:
                self.worse("operand", f"{where}: ours is a constant, the original a variable at 0x{target:05X}")
        else:
            public = max(((p.offset, p.name) for p in unit.module.publics
                          if p.segment == fixup.target_index and p.offset <= offset), default=None)
            address = unit.address(public[1]) if public else None
            if address is not None:
                if address + offset - public[0] != target:
                    self.worse("operand", f"{where}: {label(target)}, ours {public[1]}+{offset - public[0]}")
            else:
                base = target - offset
                if unit.bases.setdefault(segment.name, base) != base:
                    self.worse("operand", f"{where}: variables of {segment.name} are not in the order of the original")

    def diff(self, limit):
        """Unified difference of the two instruction lists, with names."""
        unit, original = self.unit, self.original
        if self.entry not in unit.offsets:
            return []

        def listing(code, start, names):
            out = []
            for ins in original.md.disasm(code, start):
                text = f"{ins.mnemonic} {ins.op_str}"
                for i in range(ins.size):
                    if ins.address + i in names:
                        text = f"{ins.mnemonic} {re.sub(r'0x[0-9a-f]+|(?<![a-z0-9])0(?![a-z0-9])', '@', ins.op_str)}" \
                               f"  ; {names[ins.address + i]}"
                        break
                if (ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)) \
                        and ins.operands[0].type == x86.X86_OP_IMM:
                    target = ins.operands[0].imm
                    fixed = next((names[ins.address + i] for i in range(1, ins.size) if ins.address + i in names), None)
                    if fixed:
                        text = f"{ins.mnemonic} {fixed}"
                    elif start <= target < start + len(code):
                        text = f"{ins.mnemonic} +{target - start:X}"
                    else:
                        text = f"{ins.mnemonic} {original.labels.get(target, f'{target:05X}')}"
                out.append(text)
            return out

        names = {}
        for site, fixup in original.image.fixups_in(self.entry, self.entry + self.size):
            t = fixup.target
            text = original.image.text(t) if t < CONST_END else None
            names[site] = repr(text[:30]) if text else original.labels.get(t, f"{t:05X}")
        names.update({a: n for a, n in original.labels.items() if a < CODE_END})
        theirs = listing(original.image.read(self.entry, self.size), self.entry, names)
        following = next((o for o, _ in unit.publics if o > self.offset), len(unit.text.data))
        mine = {}
        for f in unit.text.fixups:
            if self.offset <= f.offset < following:
                if f.target_kind == "ext":
                    text = unit.base(f.target) if unit.address(f.target) is None else \
                        original.labels.get(unit.address(f.target) + f.displacement, unit.base(f.target))
                else:
                    segment = unit.module.segments[f.target_index]
                    if segment.name in ("CONST", "CONST2"):
                        raw = bytes(segment.data[f.displacement:segment.data.find(0, f.displacement)])
                        text = repr(raw.decode("cp437")[:30]) if len(raw) > 1 else "constant"
                    else:
                        text = f"{segment.name}+{f.displacement}"
                mine[f.offset - self.offset] = text
        code = bytearray(unit.text.data[self.offset:following])
        for f in unit.text.fixups:              # a zero displacement would not show in the listing
            if self.offset <= f.offset and f.offset + 4 <= following and not f.self_relative and f.width == 4:
                code[f.offset - self.offset:f.offset - self.offset + 4] = struct.pack("<I", 0x11111111)
        ours = listing(bytes(code), 0, mine)
        delta = [l for l in difflib.unified_diff(theirs, ours, "original", "ours", lineterm="", n=3)]
        if not delta:                           # the same instructions in another encoding
            a, b = original.image.read(self.entry, self.size), bytes(code)
            for ins in original.md.disasm(a, self.entry):
                at = ins.address - self.entry
                if ins.address not in names and not any(ins.address + i in names for i in range(ins.size)) \
                        and a[at:at + ins.size] != b[at:at + ins.size]:
                    delta.append(f"0x{ins.address:05X} {ins.mnemonic} {ins.op_str}: original {a[at:at + ins.size].hex()}, "
                                 f"ours {b[at:at + ins.size].hex()}")
        return delta[:limit] + ([f"... {len(delta) - limit} more lines"] if len(delta) > limit else [])


@functools.lru_cache(None)
def flag_table():
    return {r["area"]: (r["version"], r["flags"]) for r in rows(ROOT / "data/flags.csv")}


def settings_of(original, addresses):
    """(release, flags) of the file that holds these functions. data/flags.csv names an area or one unit."""
    units = {r["part"]: r["unit"] for r in rows(ROOT / "data/map/parts.csv")}
    for address in addresses:
        if address in original.functions:
            _, _, part, area, _ = original.functions[address]
            return flag_table().get(units.get(part)) or flag_table().get(area, DEFAULT_FLAGS)
    return flag_table().get("game", DEFAULT_FLAGS)


def part_of(original, path, functions):
    """The part that PATH holds whole, or None. PATH is the part itself or a trial of it in a `try` folder."""
    path = path.resolve()
    if path.parent.name != "parts" and "try" not in path.parts:
        return None
    own = {original.functions[a][2] for a in functions.values() if a in original.functions}
    if len(own) != 1:
        return None
    part = own.pop()
    return part if set(functions.values()) == {a for a, f in original.functions.items() if f[2] == part} else None


def unit_of(part):
    return next(r["unit"] for r in rows(ROOT / "data/map/parts.csv") if r["part"] == part)


def file_parts(part):
    """[(part, source)] of the original source file that PART belongs to, in the order of the code."""
    table, unit = rows(ROOT / "data/map/parts.csv"), unit_of(part)
    siblings = sorted((r for r in table if r["unit"] == unit), key=lambda r: int(r["first"], 16))
    return [(r["part"], ROOT / f"src/{r['area']}/parts/{r['part']}.c") for r in siblings]


def defined_above(part):
    """The prototypes of the functions that the file defines in front of PART. They hold for the calls in it, unlike the
    parameters of functions further down or in other files (docs/codegen.md, "Calls")."""
    out = []
    for name, path in file_parts(part):
        if name == part:
            break
        if path.exists():
            for found in re.finditer(r"/\* FUNCTION: HST 0x[0-9A-Fa-f]+ \*/\s*\n([^;{}#]*?\))\s*\{", path.read_text()):
                out.append(" ".join(found[1].split()) + ";")
    return "\n".join(out)


def alone(path, part):
    """The text of PATH as the compiler sees it at its place in the original file."""
    text = path.read_text()
    last = [m.end() for m in re.finditer(r"^#include.*\n", text, re.MULTILINE)][-1:] or [0]
    line = text.count("\n", 0, last[0]) + 1
    return f"#define FILE_{unit_of(part).upper()}\n{text[:last[0]]}{defined_above(part)}\n#line {line}\n{text[last[0]:]}"


COMPILED = {}                                   # joined text and settings -> result; the parts of one file share it


def compile_text(text, name, settings):
    """(object or None, messages, function marks, global marks) of a source text."""
    key = text, *map(str, settings)
    if key not in COMPILED:
        path = ROOT / f"build/try/context/{name}-{os.getpid()}-{threading.get_ident()}.c"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        try:
            data, messages = compile_c(path, *settings)
            COMPILED[key] = data and omf.parse(data)[0], messages, marks(path, FUNCTION_MARK), marks(path, GLOBAL_MARK)
        finally:
            path.unlink()
    return COMPILED[key]


def compare_file(original, path, version=None, flags=None, whole=True):
    """(results by address, Unit or None, compiler messages) of one source file.

    A part is compiled inside its whole original file, because Watcom shares function endings across a file and applies
    the parameter types of the functions above. With WHOLE false it gets only the declarations of its place, which is
    faster and can differ at shared endings. A file that expands its small functions (-oe) is always compiled whole."""
    functions, variables = marks(path, FUNCTION_MARK), dict(marks(path, GLOBAL_MARK))
    for header in (ROOT / "src").rglob("*.h"):
        if "try" not in header.parts:
            variables = {**marks(header, GLOBAL_MARK), **variables}
    default = settings_of(original, functions.values())
    marked, module = functions, None
    if path.suffix == ".asm":
        data, messages = assemble(path)
        module = data and omf.parse(data)[0]
    else:
        settings = version or default[0], shlex.split(flags if flags is not None else default[1])
        part = part_of(original, path, functions)
        parts = [(n, path if n == part else p) for n, p in file_parts(part)] if part else []
        whole = whole or any(f.startswith("-oe") for f in settings[1])
        if whole and len(parts) > 1 and all(p.exists() for _, p in parts):
            module, messages, everything, more = compile_text(joined_text([p for _, p in parts], unit_of(part)), part, settings)
            if module is None:
                first = next((l for l in messages.splitlines() if "Error!" in l), messages[-200:]).strip()
                print(f"{path.name}: its file does not compile whole ({first}), so the part is compared alone",
                      file=sys.stderr)
            else:
                marked, variables = everything, {**variables, **more}
        if module is None:
            module, messages, _, _ = compile_text(alone(path, part) if part else path.read_text(), path.stem, settings)
    results, unit = {}, None
    if module is not None:
        unit = Unit(original, module, marked, variables)
    for name, address in sorted(functions.items(), key=lambda f: f[1]):
        if unit is None:
            comparison = Comparison(_NoUnit(original), address, name)
            comparison.worse("compile", "no object")
        else:
            comparison = Comparison(unit, address, name).run()
        results[address] = comparison
    return results, unit, messages


class _NoUnit:
    def __init__(self, original):
        self.original = original
        self.offsets = {}


def source_files(areas):
    out = []
    for area in areas:
        folder = ROOT / "src" / area
        out += sorted(folder.glob("*.c")) + sorted((folder / "parts").glob("*.c")) + sorted((folder / "dos").glob("*.asm"))
    return out


def store(original, results):
    by_part = {}
    for address, comparison in results.items():
        if address in original.functions:
            _, _, part, area, _ = original.functions[address]
            by_part.setdefault((area, part), []).append(comparison)
    for (area, part), comparisons in by_part.items():
        path = ROOT / f"data/results/{area}/{part}.csv"
        old = {r["address"]: r for r in (rows(path) if path.exists() else [])
               if original.functions.get(int(r["address"], 16), (0, 0, None))[2] == part}      # a moved function leaves
        for c in comparisons:
            old[f"0x{c.entry:05X}"] = {"address": f"0x{c.entry:05X}", "status": c.status,
                                       "detail": c.details[0] if c.details else ""}
        path.parent.mkdir(parents=True, exist_ok=True)
        temporary = path.with_suffix(".tmp")
        with temporary.open("w", newline="") as file:
            writer = csv.DictWriter(file, ["address", "status", "detail"], lineterminator="\n")
            writer.writeheader()
            writer.writerows(old[a] for a in sorted(old))
        temporary.replace(path)


def self_test(original):
    """Each kind of mistake, put into a matched function on purpose, must be reported."""
    path = ROOT / "tests/pilot/ships.c"
    results, unit, messages = compare_file(original, path)
    bad = [f"0x{a:05X} {c.status}" for a, c in results.items() if c.status != "match"]
    if unit is None or bad:
        print(messages)
        print("self-test: its functions must match first:", bad)
        return 1
    failures = 0

    def expect(label, wanted, change):
        nonlocal failures
        data, _ = compile_c(path, *([flag_table().get("game", DEFAULT_FLAGS)[0],
                                     shlex.split(flag_table().get("game", DEFAULT_FLAGS)[1])]))
        module = omf.parse(data)[0]
        changed = Unit(original, module, unit.marked, unit.globals)
        address = change(changed)
        name = next(n for n, a in unit.marked.items() if a == address)
        status = Comparison(changed, address, name).run().status
        print(f"self-test {label}: {status} (expected {wanted})")
        failures += status != wanted

    def one_byte(u):
        address = min(u.offsets)
        u.text.data[u.offsets[address]] ^= 1
        return address

    def other_operand(u):
        for address, offset in sorted(u.offsets.items()):
            end = offset + original.functions[address][0]
            for f in u.text.fixups:
                if offset <= f.offset < end and f.target_kind == "ext" and not f.self_relative:
                    f.displacement += 1
                    return address
        raise SystemExit("self-test: no function names a variable")

    def other_constant(u):
        for address, offset in sorted(u.offsets.items()):
            end = offset + original.functions[address][0]
            for f in u.text.fixups:
                if offset <= f.offset < end and f.target_kind == "seg" \
                        and u.module.segments[f.target_index].name in ("CONST", "CONST2"):
                    u.module.segments[f.target_index].data[f.displacement] ^= 1
                    return address
        raise SystemExit("self-test: no function names a constant")

    def other_call(u):
        for address, offset in sorted(u.offsets.items()):
            end = offset + original.functions[address][0]
            for f in u.text.fixups:
                if offset <= f.offset < end and f.self_relative and f.target != "__CHK":
                    f.target = "__CHK"
                    return address
        raise SystemExit("self-test: no function calls another file")

    expect("one byte", "code", one_byte)
    expect("one operand", "operand", other_operand)
    expect("one constant", "operand", other_constant)
    expect("one call target", "operand", other_call)
    # A function that ends in the ending of another one, compiled without that one, and then with a changed ending.
    path = ROOT / "tests/selftest/tail.c"
    results, tail_unit, _ = compare_file(original, path)
    statuses = [c.status for c in results.values()]
    print(f"self-test shared ending: {statuses} (expected ['tail'])")
    failures += statuses != ["tail"]
    if statuses == ["tail"]:
        address = next(iter(results))
        tail_unit.text.data[-2] ^= 1
        status = Comparison(tail_unit, address, results[address].name).run().status
        print(f"self-test other ending: {status} (expected code)")
        failures += status != "code"
    print("self-test passed" if not failures else f"self-test: {failures} failures")
    return 1 if failures else 0


def check_headers():
    """Each header must compile alone with Watcom and with a C99 compiler of the host."""
    failures, headers = 0, sorted((ROOT / "src").rglob("*.h"))
    folder = ROOT / "build/try/headers"
    folder.mkdir(parents=True, exist_ok=True)
    includes = [ROOT / "src", ROOT / "src/include", ROOT / "src/platform"]
    for header in headers:
        name = header.relative_to(ROOT / "src")
        source = folder / ("_".join(name.with_suffix("").parts) + ".c")
        source.write_text(f'#include "../../../src/{name}"\nint check_header;\n')
        data, messages = compile_c(source, *([flag_table()["game"][0], shlex.split(flag_table()["game"][1])]))
        if name.parts[:2] in (("platform", "sdl"), ("platform", "headless"), ("sound", "fm")):
            pass                                        # a backend of the portable build: Watcom never sees it
        elif data is None or "Warning!" in messages:
            failures += 1
            print(f"{name}: Watcom\n{messages.strip()[:600]}")
        compiler = shutil.which("clang") or shutil.which("gcc")
        done = subprocess.run([compiler, "-std=c99", "-Wall", "-Werror", "-fsyntax-only",
                               *[f"-I{p}" for p in includes], str(source)], capture_output=True, text=True)
        if done.returncode:
            failures += 1
            print(f"{name}: {Path(compiler).name}\n{done.stderr.strip()[:600]}")
    print(f"{len(headers)} headers, {failures} failures")
    return 1 if failures else 0


def check_rules(files):
    import listing
    total, failed = 0, 0
    for path in files:
        failures, count = listing.check(path.resolve())
        total, failed = total + count, failed + len(failures)
        for line in failures:
            print(f"{path.name}: {line}")
    print(f"{len(files)} files, {total} statements about the compiler: {total - failed} true, {failed} false")
    return 1 if failed else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("files", nargs="*", type=Path)
    parser.add_argument("--function", help="report only this address")
    parser.add_argument("--area", help="all source files of these areas, comma-separated")
    parser.add_argument("--all", action="store_true")
    parser.add_argument("--write", action="store_true", help="store the results in data/results")
    parser.add_argument("--lint", action="store_true")
    parser.add_argument("--diff", type=int, default=40, help="lines of difference per function, 0 for none")
    parser.add_argument("--version")
    parser.add_argument("--flags")
    parser.add_argument("--self-test", action="store_true")
    parser.add_argument("--headers", action="store_true", help="compile each header of src alone")
    parser.add_argument("--warnings", action="store_true", help="show the compiler's warnings")
    args = parser.parse_args()
    if args.headers:
        sys.exit(check_headers())
    rules = [f for f in args.files if f.resolve().parent.name == "codegen"]
    if rules:                                   # tests of docs/codegen.md, which name their own code
        sys.exit(check_rules(rules))
    original = Original()
    if args.self_test:
        sys.exit(self_test(original))
    areas = "game,library,miles" if args.all else args.area
    files = [f.resolve() for f in args.files] + (source_files(areas.split(",")) if areas else [])
    if not files:
        sys.exit("no source files")
    everything, failed = {}, []
    for path in files:
        results, unit, messages = compare_file(original, path, args.version, args.flags)
        name = path.relative_to(ROOT)
        if unit is None:
            failed.append(str(name))
            print(f"{name}: does not compile\n{messages}")
        elif args.warnings and "Warning!" in messages:
            print("\n".join(l for l in messages.splitlines() if "Warning!" in l))
        if not results:
            print(f"{name}: no function marks")
            failed.append(str(name))
        everything.update(results)
        for address, c in results.items():
            if args.function and address != int(args.function, 16):
                continue
            if c.status == "match" and (len(files) > 1 or args.all or args.area):
                continue
            print(f"0x{address:05X} {c.name}: {c.status}")
            if unit is None:
                continue
            for detail in c.details:
                print(f"    {detail}")
            if c.status in ("code", "operand") and args.diff:
                for line in c.diff(args.diff):
                    print("    | " + line)
    if args.write:
        store(original, everything)
    totals = {s: sum(c.status == s for c in everything.values()) for s in ORDER}
    print(f"{len(files)} files, {len(everything)} functions: " + ", ".join(f"{n} {s}" for s, n in totals.items() if n))
    lint = 0
    if args.lint:
        import lint_source
        lint = lint_source.run(files)
    sys.exit(1 if failed or lint or totals["code"] + totals["operand"] + totals["compile"] else 0)


if __name__ == "__main__":
    main()
