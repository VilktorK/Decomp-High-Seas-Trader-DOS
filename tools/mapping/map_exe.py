"""Turn the exe into the project's lists: functions, source files (units), parts, and globals.

    tools/box python3 tools/mapping/match_libs.py         # first: build/map/library.csv
    tools/box python3 tools/mapping/map_exe.py            # write data/map/*.csv and build/map/facts.pickle
    tools/box python3 tools/mapping/map_exe.py --check    # every byte of the code has exactly one row

A function's row runs from its entry to its last byte of code. Switch tables, alignment bytes, and data in the
code segment have rows of their own. A table row belongs to the function behind it, which uses it.

A unit is one original source file. Watcom puts the constants of a file together, in the order of the files, and
merges equal strings of one file. So a string that stands twice in the exe proves a border between its users, and
one string that two functions use proves that they are in one file.
"""
import argparse
import bisect
import collections
import csv
import pickle
import struct
import sys

import capstone
from capstone import x86

from image import CODE, DATA, ROOT, STACK_CHECK, Image

MAP, BUILD = ROOT / "data/map", ROOT / "build/map"
CODE_END = CODE + 0x734CD
CONST_END = 0x971DC             # string literals and floating-point constants below, variables from here on
GAME, LIBRARY, GAME_END = 0x10B8B, 0x66E86, 0x6C14E
# The code of the Miles sound library, outside the runtime that the library placer finds.
MILES = [(0x10010, GAME), (0x6C8C2, 0x712A3), (0x730F4, 0x73AEB), (0x73B5E, 0x7414D), (0x7430F, 0x7A0F3),
         (0x7CF20, 0x7EF16)]
ASSEMBLY = {0x730F4, 0x7CF20}   # of these regions, the hand-written ones: timer and mixers
# The first function of each source file of the game and its graphics library. The proof is in docs/map.md, "Files".
GAME_FILES = (0x10B8B, 0x3258B, 0x3EB51, 0x4DE34, 0x53AA1, 0x5DB71, 0x616FD, 0x623C8, 0x66E86, 0x67A82, 0x6803A)
# Files inside one region of the Miles library. A part that such a border falls into is split there.
FILE_BORDERS = {0x75C78: "proven",      # m7430F: a file without the optimizer starts here,
                0x762A0: "proven",      #         the optimized one goes on behind 12 bytes of padding,
                0x79764: "proven"}      #         and the wave synthesizer is again built without it
SAVE, LOAD_END = 0x623C8, 0x630BF
FIELDS = {"functions": "address size kind area unit part".split(),
          "units": "unit area first last functions bytes border".split(),
          "parts": "part unit area first last functions bytes".split(),
          "globals": "address size units saved".split()}


def write(name, rows):
    MAP.mkdir(parents=True, exist_ok=True)
    with (MAP / f"{name}.csv").open("w", newline="") as file:
        writer = csv.writer(file, lineterminator="\n")
        writer.writerow(FIELDS[name])
        writer.writerows(rows)


def read(name):
    with (MAP / f"{name}.csv").open(newline="") as file:
        return list(csv.DictReader(file))


def miles_region(address):
    for start, end in MILES:
        if start <= address < end:
            return start
    return None


# Functions that no call, pointer or stack check shows, so their rows read as data: the interrupt handlers and
# their two palette helpers, and functions whose whole body Watcom folded into a jump to equal code of the file.
# They split rows only, so units and parts stay as they are.
HIDDEN = (0x35745, 0x3C4F0, 0x3C4FA, 0x3C504, 0x3C50E, 0x68045, 0x68237, 0x68365, 0x6847F, 0x6849C, 0x6C144)


def split(rows):
    out = []
    for address, size, kind, area, unit, part in rows:
        start = int(address, 16)
        inside = [a for a in HIDDEN if start <= a < start + size]
        if not inside:
            out.append([address, size, kind, area, unit, part])
            continue
        if not part:                                    # behind the last function of the library
            kind, area, unit, part = "game", "library", out[-1][4], out[-1][5]
        for a, end in zip(inside, inside[1:] + [start + size]):
            out.append([f"0x{a:05X}", end - a, "game", area, unit, part])
    return out


def corrected(rows):
    """Apply data/map/corrections.csv: rows that the source proved and this scan cannot find. Each row of
    that file replaces the scanned rows that it covers, from its first address."""
    path = MAP / "corrections.csv"
    if not path.exists():
        return rows
    with path.open(newline="") as file:
        fixed = [[r["address"], int(r["size"]), r["kind"], r["area"], r["unit"], r["part"]] for r in csv.DictReader(file)]
    spans = [(int(r[0], 16), int(r[0], 16) + r[1]) for r in fixed]
    kept = [r for r in rows if not any(a <= int(r[0], 16) < b for a, b in spans)]
    return sorted(kept + fixed, key=lambda r: int(r[0], 16))


class Map:
    def __init__(self):
        self.image = Image()
        self.code = bytes(self.image.objects[0].data)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True
        with (BUILD / "library.csv").open(newline="") as file:
            self.library = [(int(r["address"], 16), int(r["size"]), r["library"], r["module"], r["symbol"])
                            for r in csv.DictReader(file)]
        with (MAP / "runtime.csv").open(newline="") as file:
            self.symbols = {r["name"]: int(r["address"], 16) for r in csv.DictReader(file)}
        self.instructions = {}          # address -> instruction
        self.covered = bytearray(len(self.code))
        self.starts = set()
        self.discover()

    def runtime(self, address):
        i = bisect.bisect_right(self.library, (address, 1 << 30)) - 1
        return i >= 0 and address < self.library[i][0] + self.library[i][1]

    def byte(self, address):
        return self.code[address - CODE]

    def decode(self, address):
        return next(self.md.disasm(self.code[address - CODE:address - CODE + 15], address, 1), None)

    def string_in_code(self, address):
        end = self.code.find(b"\0", address - CODE)
        text = self.code[address - CODE:end]
        return len(text) >= 4 and all(32 <= c < 127 or c in (9, 10, 13) for c in text)

    def table_entry(self, address):
        """Whether the four bytes at ADDRESS are an address that no instruction holds."""
        f = self.image.fixups.get(address)
        return f is not None and address < CODE_END and CODE <= f.target < CODE_END and not self.covered[address - CODE]

    def descend(self, work):
        while work:
            a = work.pop()
            while CODE <= a < CODE_END and a not in self.instructions:
                if a in self.image.fixups and CODE <= self.image.fixups[a].target < CODE_END \
                        and (a - 4 in self.image.fixups or a + 4 in self.image.fixups):
                    break                       # a switch table
                ins = self.decode(a)
                if ins is None:
                    break
                self.instructions[a] = ins
                self.covered[a - CODE:a - CODE + ins.size] = b"\1" * ins.size
                if (ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)) \
                        and ins.operands[0].type == x86.X86_OP_IMM:
                    target = ins.operands[0].imm
                    work.append(target)
                    if ins.group(capstone.CS_GRP_CALL) and miles_region(target) is not None:
                        self.starts.add(target)
                if ins.mnemonic in ("ret", "retf", "jmp", "iretd"):
                    break
                a += ins.size

    def no_op(self, address):
        """The size of the alignment instruction at ADDRESS, 0 when there is none."""
        if self.byte(address) == 0:
            return 1
        ins = self.decode(address)
        if ins is None:
            return 0
        o = ins.operands
        if ins.mnemonic == "nop":
            return ins.size
        if ins.mnemonic == "mov" and o[0].type == o[1].type == x86.X86_OP_REG and o[0].reg == o[1].reg:
            return ins.size
        if ins.mnemonic == "lea" and o[1].type == x86.X86_OP_MEM and o[1].mem.base == o[0].reg \
                and o[1].mem.index == 0 and o[1].mem.disp == 0:
            return ins.size
        return 0

    def gaps(self):
        at = 0
        while at < len(self.code):
            if self.covered[at]:
                at += 1
                continue
            end = self.covered.find(b"\1", at)
            end = len(self.code) if end < 0 else end
            yield CODE + at, CODE + end
            at = end

    def discover(self):
        image = self.image
        # Every game function starts with "push <frame size>; call <stack check>".
        self.game = []
        for i in range(len(self.code) - 5):
            if self.code[i] == 0xE8 and CODE + i + 5 + struct.unpack_from("<i", self.code, i + 1)[0] == STACK_CHECK:
                start = CODE + i - (5 if self.code[i - 5] == 0x68 else 2)
                if GAME <= start < GAME_END:
                    self.game.append(start)
        self.starts.update(self.game)
        runtime = []
        for address, *_ in self.library:
            runtime.append(address)
        self.descend(list(self.game) + [image.entry] + runtime)
        pointers = [f.target for s, f in image.fixups.items() if CODE <= f.target < CODE_END]
        entries = {f.target for s, f in image.fixups.items() if self.table_entry(s)}
        for target in sorted(set(pointers) - entries):
            if miles_region(target) is not None and not self.string_in_code(target):
                self.starts.add(target)
                self.descend([target])
        self.descend([image.fixups[s].target for s in image.fixups if self.table_entry(s)])
        # The library was linked as whole objects, so Miles has functions that nothing calls: code behind a
        # return or a jump, after its alignment bytes.
        changed = True
        while changed:
            changed = False
            for start, end in list(self.gaps()):
                region = miles_region(start)
                if region is None or region in ASSEMBLY:
                    continue
                a = start
                while a < end and (size := self.no_op(a)):
                    a += size
                if a >= end or self.table_entry(a) or self.string_in_code(a):
                    continue
                before = self.previous(start)
                if before is None or before.mnemonic not in ("ret", "retf", "jmp"):
                    continue
                if self.byte(a) not in (0x50, 0x51, 0x52, 0x53, 0x55, 0x56, 0x57, 0x83, 0x81, 0x8B, 0xC3, 0x31, 0xB8,
                                        0xA1):
                    continue
                self.starts.add(a)
                self.descend([a])
                changed = True
                break
        self.starts.update(a for a, _, _, _, _ in self.library)
        self.starts.update(a for name, a in self.symbols.items() if ":" not in name and CODE <= a < CODE_END
                           and self.runtime(a))
        self.entries = sorted(self.starts)
        self.tables = sorted(s for s in image.fixups if CODE <= s < CODE_END and self.table_entry(s))

    def previous(self, address):
        for back in range(1, 16):
            ins = self.instructions.get(address - back)
            if ins is not None and ins.address + ins.size == address:
                return ins
        return None

    def kind(self, address):
        if self.runtime(address):
            return "runtime", ""
        if GAME <= address < GAME_END:
            return "game", "library" if address >= LIBRARY else "game"
        region = miles_region(address)
        if region is None:
            return "runtime", ""
        return "miles-asm" if region in ASSEMBLY else "miles", "miles"

    # -- references ------------------------------------------------------------------------------------

    def extents(self):
        """[(start, end, row kind, function)] that cover the whole code."""
        out, entries = [], self.entries
        bounds = [CODE] if entries[0] != CODE else []
        for index, start in enumerate(entries):
            end = entries[index + 1] if index + 1 < len(entries) else CODE_END
            last = end
            while last > start and not self.covered[last - 1 - CODE]:
                last -= 1
            follower = entries[index + 1] if index + 1 < len(entries) else None
            if last == start:               # data only, such as the tables of the mixers
                out.append((start, end, "data", start))
                continue
            tail = last
            while tail < end and (size := self.no_op(tail)) and tail + size <= end and not self.table_entry(tail):
                tail += size
            table = tail < end and any(tail <= t < end for t in self.tables)
            if table:
                out.append((start, last, None, start))
                if tail > last:
                    out.append((last, tail, "padding", follower or start))
                out.append((tail, end, "table", follower or start))
            elif tail == end and tail > last:
                out.append((start, last, None, start))
                out.append((last, end, "padding", follower or start))
            elif self.runtime(start) or miles_region(start) is None:
                out.append((start, last, None, start))
                if end > last:
                    out.append((last, end, "data", follower or start))
            elif miles_region(start) is not None and self.string_in_code(tail):
                out.append((start, last, None, start))
                out.append((last, end, "data", follower or start))
            else:                           # code that nothing reaches stays part of its function
                out.append((start, end, None, start))
        if bounds:
            out.insert(0, (CODE, entries[0], "data", entries[0]))
        return out

    def references(self):
        """Per function: constants, variables, calls and jumps."""
        owner = lambda a: self.entries[bisect.bisect_right(self.entries, a) - 1]
        consts, variables = collections.defaultdict(set), collections.defaultdict(set)
        for site, f in self.image.fixups.items():
            if CODE <= site < CODE_END and f.target >= DATA:
                bucket = consts if f.target < CONST_END else variables
                bucket[owner(site)].add(f.target)
        calls, jumps = collections.defaultdict(set), collections.defaultdict(set)
        for a, ins in self.instructions.items():
            if not (ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)):
                continue
            if ins.operands[0].type != x86.X86_OP_IMM:
                continue
            source, target = owner(a), ins.operands[0].imm
            if ins.group(capstone.CS_GRP_CALL):
                calls[source].add(target)
            elif target in self.starts or owner(target) != source:
                jumps[source].add(target)
        return consts, variables, calls, jumps

    # -- units and parts -------------------------------------------------------------------------------

    def units(self):
        """{function: unit name} and {unit: border}."""
        unit, border = {}, {}
        for address in self.entries:
            if self.kind(address)[0] == "game":
                unit[address] = f"u{GAME_FILES[bisect.bisect_right(GAME_FILES, address) - 1]:05X}"
                border[unit[address]] = "proven"
        for address in self.entries:
            kind, _ = self.kind(address)
            if kind == "runtime":
                i = bisect.bisect_right(self.library, (address, 1 << 30)) - 1
                if i >= 0 and address < self.library[i][0] + self.library[i][1]:
                    unit[address] = f"rt_{self.library[i][3]}"
                    border[unit[address]] = "proven"
                else:
                    unit[address] = "rt_unplaced"
                    border[unit[address]] = "likely"
            elif kind != "game":
                unit[address] = f"m{miles_region(address):05X}"
                border[unit[address]] = "likely"
        return unit, border

    def parts(self):
        """{function: part name}. The parts keep the borders of parts.csv, because the source files carry their names; a
        part that a file starts in is split there."""
        starts = sorted({int(r["first"], 16) for r in read("parts")} | set(GAME_FILES))
        return {a: f"p{starts[bisect.bisect_right(starts, a) - 1]:05X}" for a in self.entries
                if self.kind(a)[0] != "runtime"}

    def file_borders(self, unit, border, part):
        """Move the functions from each FILE_BORDERS address on into a unit of their own, and split the part that
        holds the address at that address (its name is the address of the first function behind the border)."""
        for start, level in FILE_BORDERS.items():
            old, new = unit[start], f"{unit[start][0]}{start:05X}"
            for f in list(unit):
                if unit[f] == old and f >= start:
                    unit[f] = new
            held = part[start]
            if any(part.get(f) == held and f < start for f in part):
                for f in list(part):
                    if part.get(f) == held and f >= start:
                        part[f] = f"p{start:05X}"
            border[new] = level

    # -- output ----------------------------------------------------------------------------------------

    def build(self):
        extents = self.extents()
        consts, variables, calls, jumps = self.references()
        size = collections.Counter()
        for start, end, row, function in extents:
            size[function] += end - start
        unit, border = self.units()
        part = self.parts()
        self.file_borders(unit, border, part)
        rows = []
        for start, end, row, function in extents:
            kind, area = self.kind(function)
            rows.append([f"0x{start:05X}", end - start, row or kind, area, unit[function], part.get(function, "")])
        rows = corrected(split(rows))
        write("functions", rows)
        for table, key, names in (("units", unit, border), ("parts", part, None)):
            members = collections.defaultdict(list)
            for f, name in key.items():
                members[name].append(f)
            out = []
            for name, functions in sorted(members.items(), key=lambda m: min(m[1])):
                _, area = self.kind(min(functions))
                line = [name] if table == "units" else [name, unit[min(functions)]]
                line += [area, f"0x{min(functions):05X}", f"0x{max(functions):05X}", len(functions),
                         sum(size[f] for f in functions)]
                if table == "units":
                    line.append(names[name])
                out.append(line)
            write(table, out)
        self.globals(variables, unit)
        BUILD.mkdir(parents=True, exist_ok=True)
        hidden = {int(r[0], 16): r for r in rows if int(r[0], 16) in HIDDEN}
        unit.update({a: r[4] for a, r in hidden.items()})
        part.update({a: r[5] for a, r in hidden.items()})
        facts = {"entries": sorted(set(self.entries) | set(hidden)), "unit": unit, "part": part, "size": dict(size),
                 "calls": {k: sorted(v) for k, v in calls.items()}, "jumps": {k: sorted(v) for k, v in jumps.items()},
                 "consts": {k: sorted(v) for k, v in consts.items()},
                 "variables": {k: sorted(v) for k, v in variables.items()}}
        (BUILD / "facts.pickle").write_bytes(pickle.dumps(facts))

    def saved_ranges(self):
        """The variables that the save and load functions pass to fwrite and fread."""
        calls = {self.symbols.get("fwrite_"), self.symbols.get("fread_")}
        ranges, registers = [], {}
        for a in sorted(k for k in self.instructions if SAVE <= k < LOAD_END):
            ins = self.instructions[a]
            o = ins.operands
            if ins.mnemonic == "mov" and o[0].type == x86.X86_OP_REG and o[1].type == x86.X86_OP_IMM:
                registers[ins.reg_name(o[0].reg)] = o[1].imm
            elif ins.group(capstone.CS_GRP_CALL):
                if o[0].type == x86.X86_OP_IMM and o[0].imm in calls:
                    pointer, width, count = (registers.get(r, 0) for r in ("eax", "edx", "ebx"))
                    if pointer >= CONST_END:
                        ranges.append((pointer, max(1, width * count)))
                registers = {}
        return ranges

    def globals(self, variables, unit):
        users = collections.defaultdict(set)
        for function, targets in variables.items():
            for t in targets:
                users[t].add(unit[function])
        for site, f in self.image.fixups.items():
            if site >= DATA and f.target >= CONST_END:
                users.setdefault(f.target, set())
        saved = self.saved_ranges()
        addresses = sorted(users) + [DATA + self.image.objects[1].size]
        rows = []
        for address, following in zip(addresses, addresses[1:]):
            is_saved = any(p < following and address < p + n for p, n in saved)
            rows.append([f"0x{address:05X}", following - address, " ".join(sorted(users[address])), int(is_saved)])
        write("globals", rows)


def check():
    at, problems = CODE, []
    for row in read("functions"):
        start, size = int(row["address"], 16), int(row["size"])
        if start != at or size <= 0:
            problems.append(f"0x{at:05X}: next row starts at {row['address']} with size {size}")
        at = start + size
    if at != CODE_END:
        problems.append(f"the rows end at 0x{at:05X}, the code ends at 0x{CODE_END:05X}")
    totals = collections.Counter()
    for row in read("functions"):
        totals[row["kind"]] += int(row["size"])
    print("bytes by kind:", dict(totals))
    for p in problems[:20]:
        print(p)
    print(f"{len(problems)} problems")
    return 1 if problems else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true")
    if parser.parse_args().check:
        sys.exit(check())
    Map().build()
    sys.exit(check())


if __name__ == "__main__":
    main()
