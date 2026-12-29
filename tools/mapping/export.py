"""Write the evidence for the source: build/units/<part>/info.txt and code.asm, and the input of Ghidra.

    tools/box python3 tools/mapping/export.py            # after map_exe.py
    tools/box tools/mapping/decompile.sh                 # then: code.c of each part

    tools/box python3 tools/mapping/export.py --evidence # build/evidence, with the names of data/symbols
    tools/box python3 tools/mapping/export.py --evidence p672CE # one part, then decompile.sh evidence
    tools/box tools/mapping/decompile.sh evidence

Both take names from data/symbols/*.csv when they exist, and record fields from src/include/types.h, so a second
run shows them.
"""
import bisect
import collections
import csv
import pickle
import re
import struct
import sys

import capstone
from capstone import x86

from image import CODE, DATA, ROOT, STACK_CHECK
from map_exe import CODE_END, CONST_END, Map, read

UNITS, GHIDRA = ROOT / ("build/evidence" if "--evidence" in sys.argv else "build/units"), ROOT / "build/ghidra"
SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "short": 2, "unsigned short": 2, "int": 4,
           "unsigned int": 4, "unsigned": 4, "float": 4, "double": 8}
# Register arguments of the runtime functions that are not variadic.
RUNTIME = {name: count for count, names in enumerate(
    ("rand_ clock_ getch_ kbhit_ __cmain _disable_ _enable_",
     "abs_ atoi_ free_ malloc_ fclose_ exit_ strlen_ isalpha_ isdigit_ tolower_ toupper_ srand_ time_ sleep_ "
     "__delay_ labs_ close_ delay_ fflush_ fgetc_ ftell_ remove_ puts_ getenv_ inp_ atol_ atof_ nosound_ sound_",
     "fopen_ strcpy_ strcmp_ strcat_ stricmp_ strcmpi_ fputs_ fputc_ outp_ strchr_ strrchr_ strstr_ realloc_ "
     "calloc_ rename_ getcwd_",
     "memcpy_ memset_ memmove_ memcmp_ memchr_ fseek_ fgets_ int386_ itoa_ ltoa_ strncpy_ strncmp_ strnicmp_ "
     "open_ read_ write_ lseek_",
     "fread_ fwrite_ int386x_ setvbuf_"))
    for name in names.split()}
VARIADIC = set("printf_ sprintf_ fprintf_ scanf_ sscanf_ fscanf_ cprintf_ open_ sopen_".split())
REGISTERS = ("eax", "edx", "ebx", "ecx")        # Watcom passes arguments in these, in this order
FAMILY = {r: full for full, names in {"eax": "eax ax al ah", "edx": "edx dx dl dh", "ebx": "ebx bx bl bh",
                                      "ecx": "ecx cx cl ch"}.items() for r in names.split()}


ONLY = {a for a in sys.argv[1:] if not a.startswith("-")}       # part names: write only these


def structs():
    """{struct of types.h: (size, [(offset, element size, count, name, struct or None)])}."""
    path = ROOT / "src/include/types.h"
    if not path.exists():
        return {}
    text = re.sub(r"/\*.*?\*/", " ", path.read_text(), flags=re.DOTALL)
    out = {}
    for body, name in re.findall(r"typedef struct \w*\s*\{(.*?)\}\s*(\w+)\s*;", text, flags=re.DOTALL):
        offset, fields = 0, []
        for line in body.split(";"):
            found = re.match(r"\s*([\w ]+?)\s*(\*?)\s*(\w+)\s*((?:\[\d+\]\s*)*)$", line)
            if not found:
                continue
            kind, pointer, field, bounds = found.groups()
            inner = kind if kind in out and not pointer else None
            size = 4 if pointer else out[inner][0] if inner else SCALARS.get(kind, 4)
            count = 1
            for bound in re.findall(r"\d+", bounds):
                count *= int(bound)
            fields.append((offset, size, count, field, inner))
            offset += size * count
        out[name] = offset, fields
    return out


def member(layout, kind, offset):
    """The member of struct KIND at OFFSET, such as ".batteries[2].gunCount"."""
    for start, size, count, name, inner in layout[kind][1]:
        if start <= offset < start + size * count:
            index, rest = divmod(offset - start, size)
            text = f".{name}" + (f"[{index}]" if count > 1 else "")
            return text + (member(layout, inner, rest) if inner else f"+{rest}" if rest else "")
    return f"+{offset}"


class Export:
    def __init__(self):
        self.map = Map()
        self.image = self.map.image
        self.facts = pickle.loads((ROOT / "build/map/facts.pickle").read_bytes())
        self.entries = self.facts["entries"]
        self.map.descend([e for e in self.entries if e not in self.map.instructions])
        self.map.starts.update(self.entries)
        self.rows = read("functions")
        self.names = {a: n for n, a in self.map.symbols.items() if ":" not in n}
        self.names[STACK_CHECK] = "__CHK"
        self.layout, self.tables = structs(), []
        if (ROOT / "data/symbols/tables.csv").exists():
            with (ROOT / "data/symbols/tables.csv").open(newline="") as file:
                for r in csv.DictReader(file):
                    if r["type"] in self.layout:
                        base = int(r["address"], 16)
                        end = base + self.layout[r["type"]][0] * int(r["count"])
                        self.tables.append((base, end, r["type"], r["name"]))
                        self.names[base] = r["name"]
        for path in [ROOT / f"data/symbols/{area}.csv" for area in ("game", "library", "miles")]:
            if not path.exists():
                continue
            with path.open(newline="") as file:
                for r in csv.DictReader(file):
                    self.names[int(r["address"], 16)] = r["name"]
        self.code_rows = collections.defaultdict(list)          # function -> [(start, end, kind)]
        starts = [int(r["address"], 16) for r in self.rows]
        for r, start in zip(self.rows, starts):
            owner = self.entries[bisect.bisect_right(self.entries, start) - 1]
            if r["kind"] in ("table", "padding", "data"):       # it belongs to the function behind it
                after = bisect.bisect_left(self.entries, start)
                owner = self.entries[after] if after < len(self.entries) and r["part"] else owner
            self.code_rows[owner].append((start, start + int(r["size"]), r["kind"]))
        self.regs = {a: self.uses(a) for a in self.entries}
        for _ in range(4):                                      # a register can pass through to a callee
            for a in self.entries:
                self.regs[a] = max(self.regs[a], self.passed_through(a))
        self.callers = collections.defaultdict(set)
        for table in (self.facts["calls"], self.facts["jumps"]):
            for f, targets in table.items():
                for t in targets:
                    self.callers[t].add(f)

    def name(self, address):
        return self.names.get(address) or f"sub_{address:05X}"

    def variable(self, address):
        """The C expression of the variable at ADDRESS, or None."""
        for base, end, kind, name in self.tables:
            if base <= address < end:
                index, offset = divmod(address - base, self.layout[kind][0])
                one = end - base == self.layout[kind][0]
                return f"{name}{'' if one else f'[{index}]'}{member(self.layout, kind, offset)}"
        return self.names.get(address)

    def instructions(self, start, end):
        a = start
        while a < end:
            ins = self.map.instructions.get(a)
            if ins is None:
                a += 1
                continue
            yield ins
            a += ins.size

    def convention(self, address):
        _, area = self.map.kind(address)
        return "cdecl" if area == "miles" else "watcall"

    def runtime_lines(self):
        """The Ghidra input of the runtime functions, which have no part."""
        lines = []
        for name, a in sorted(self.map.symbols.items(), key=lambda s: s[1]):
            if ":" in name or not CODE <= a < CODE_END or not self.map.runtime(a):
                continue
            if a == STACK_CHECK:
                lines.append(f"{a:x}\tstackcheck\t0\t1\t__CHK\t\n")
            elif name in VARIADIC:
                lines.append(f"{a:x}\tvariadic\t0\t0\t{name}\t\n")
            elif name == "__chp":                   # truncates ST0 and keeps every register
                lines.append(f"{a:x}\thelper\t0\t0\t{name}\t\n")
            elif name == "__assert_":
                lines.append(f"{a:x}\twatcall\t3\t3\t{name}\t\n")
            elif name in RUNTIME:
                lines.append(f"{a:x}\twatcall\t{min(RUNTIME[name], 4)}\t{RUNTIME[name]}\t{name}\t\n")
            else:
                lines.append(f"{a:x}\tname\t0\t0\t{name}\t\n")
        return lines

    def body(self, address):
        return [(s, e) for s, e, kind in self.code_rows[address] if kind not in ("table", "padding", "data")]

    def uses(self, address):
        """How many argument registers the function reads before it writes them, on the path from its entry."""
        written, highest = set(), 0
        for start, end in self.body(address):
            for ins in self.instructions(start, end):
                if ins.mnemonic == "push":
                    continue
                if ins.group(capstone.CS_GRP_CALL):
                    if ins.operands[0].type == x86.X86_OP_IMM and ins.operands[0].imm == STACK_CHECK:
                        continue
                    return highest
                if ins.mnemonic.startswith("j") or ins.mnemonic == "ret":
                    return highest
                read, write = ins.regs_access()
                read = {FAMILY.get(ins.reg_name(r)) for r in read}
                o = ins.operands
                if ins.mnemonic in ("xor", "sub") and len(o) == 2 and o[0].type == o[1].type == x86.X86_OP_REG \
                        and o[0].reg == o[1].reg:
                    read = set()
                for i, register in enumerate(REGISTERS):
                    if register in read and register not in written:
                        highest = max(highest, i + 1)
                written |= {FAMILY.get(ins.reg_name(r)) for r in write}
        return highest

    def passed_through(self, address):
        written = set()
        for start, end in self.body(address):
            for ins in self.instructions(start, end):
                if ins.mnemonic == "push":
                    continue
                if ins.group(capstone.CS_GRP_CALL):
                    target = ins.operands[0].imm if ins.operands[0].type == x86.X86_OP_IMM else None
                    if target == STACK_CHECK:
                        continue
                    wanted = self.regs.get(target, 0)
                    return max([i + 1 for i in range(wanted) if REGISTERS[i] not in written], default=0)
                if ins.mnemonic.startswith("j") or ins.mnemonic == "ret":
                    return 0
                written |= {FAMILY.get(ins.reg_name(r)) for r in ins.regs_access()[1]}
        return 0

    def stack_bytes(self, address):
        out = 0
        for start, end in self.body(address):
            for ins in self.instructions(start, end):
                if ins.mnemonic == "ret" and ins.operands:
                    out = max(out, ins.operands[0].imm)
        return out

    def describe(self, target, width):
        """What the operand that holds the address TARGET means."""
        if CODE <= target < CODE_END:
            return self.name(target) if target in self.map.starts else f"code {target:05X}"
        text = self.image.text(target)
        if text is not None and target < CONST_END:
            return repr(text[:60])
        if target < CONST_END and width in (4, 8):
            raw = self.image.read(target, width)
            return f"{'double' if width == 8 else 'float'} {struct.unpack('<d' if width == 8 else '<f', raw)[0]!r}"
        return self.variable(target) or f"{self.image.section(target)} {target:05X}"

    def asm(self, functions):
        out = []
        for function in functions:
            out.append(f"\n; ---- {self.name(function)}  0x{function:05X}")
            for start, end, kind in sorted(self.code_rows[function]):
                if kind == "padding":
                    out.append(f"; {start:05X}: {end - start} bytes of alignment")
                    continue
                if kind in ("table", "data"):
                    out.append(f"; {start:05X}: {kind}, {end - start} bytes")
                    a = start
                    while a < end:
                        if a in self.image.fixups:
                            out.append(f"{a:05X}  dd {self.image.fixups[a].target:05X}")
                            a += 4
                        else:
                            stop = min([end] + [s for s in self.image.sites if a < s < end][:1] + [a + 16])
                            out.append(f"{a:05X}  db {self.image.read(a, stop - a).hex(' ')}")
                            a = stop
                    continue
                targets = {ins.operands[0].imm for ins in self.instructions(start, end)
                           if ins.group(capstone.CS_GRP_JUMP) and ins.operands[0].type == x86.X86_OP_IMM}
                listed = list(self.instructions(start, end))
                for ins, following in zip(listed, listed[1:] + [None]):
                    if ins.address in targets:
                        out.append(f"L{ins.address:05X}:")
                    operands, comments = ins.op_str, []
                    if (ins.group(capstone.CS_GRP_CALL) or ins.group(capstone.CS_GRP_JUMP)) \
                            and ins.operands[0].type == x86.X86_OP_IMM:
                        t = ins.operands[0].imm
                        operands = self.name(t) if t in self.map.starts or t == STACK_CHECK else f"L{t:05X}"
                    for _, fixup in self.image.fixups_in(ins.address, ins.address + ins.size):
                        width = next((o.size for o in ins.operands if o.type == x86.X86_OP_MEM), 0)
                        # "mov eax, [x - 3]; sar eax, 24" reads the char x, and the same from x - 2 with 16 a short.
                        shift = following.operands[1].imm if following and following.mnemonic == "sar" and width == 4 \
                            and ins.mnemonic == "mov" and following.operands[0].type == x86.X86_OP_REG \
                            and following.operands[1].type == x86.X86_OP_IMM \
                            and following.operands[0].reg == ins.operands[0].reg else 0
                        kind = {24: "char ", 16: "short "}.get(shift, "")
                        comments.append(kind + self.describe(fixup.target + (shift // 8 if kind else 0),
                                                            4 - shift // 8 if kind else width))
                    line = f"{ins.address:05X}  {ins.mnemonic} {operands}"
                    out.append(f"{line:<60}; {', '.join(comments)}" if comments else line)
        return "\n".join(out) + "\n"

    def info(self, part, functions):
        out = [f"part {part}, unit {self.facts['unit'][functions[0]]}", "",
               "functions: address, size, argument registers read, bytes that ret removes, name"]
        accesses = collections.defaultdict(collections.Counter)
        strings, callers, callees = {}, set(), set()
        for f in functions:
            size = sum(e - s for s, e, kind in self.code_rows[f] if kind not in ("table", "padding"))
            out.append(f"  0x{f:05X} {size:5} regs={self.regs[f]} ret={self.stack_bytes(f)} {self.name(f)}"
                       f"  ({self.convention(f)})")
            callers |= self.callers.get(f, set())
            callees |= set(self.facts["calls"].get(f, [])) | set(self.facts["jumps"].get(f, []))
            for start, end in self.body(f):
                for ins in self.instructions(start, end):
                    memory = [o for o in ins.operands if o.type == x86.X86_OP_MEM]
                    for _, fixup in self.image.fixups_in(ins.address, ins.address + ins.size):
                        t = fixup.target
                        if t < DATA:
                            continue
                        if t < CONST_END:
                            strings[t] = self.describe(t, memory[0].size if memory else 0)
                            continue
                        o = next((o for o in memory if o.mem.disp == t), None)
                        if o is None:
                            accesses[t]["address taken"] += 1
                        else:
                            indexed = "+index" if o.mem.base or o.mem.index else ""
                            write = "write" if ins.operands[0] == o and ins.mnemonic not in ("cmp", "test", "push") \
                                and not ins.mnemonic.startswith(("fld", "fild", "fcom", "fadd", "fsub", "fmul",
                                                                 "fdiv")) else "read"
                            if ins.mnemonic.startswith(("fst", "fist")):
                                write = "write"
                            accesses[t][f"{o.size}{indexed} {write}"] += 1
        outside = lambda group: sorted(a for a in group if a not in functions and a in self.map.starts)
        out.append("\ncallers: " + ", ".join(f"{self.name(a)} ({self.facts['part'].get(a, 'rt')})"
                                             for a in outside(callers)))
        out.append("callees: " + ", ".join(f"{self.name(a)} ({self.facts['part'].get(a, 'rt')})"
                                           for a in outside(callees)))
        out.append("\nconstants and strings:")
        out += [f"  {a:05X} {text}" for a, text in sorted(strings.items())]
        out.append("\nvariables: * = this part owns it, address, then each access as <bytes>[+index] <read|write>: count")
        for a, kinds in sorted(accesses.items()):
            out.append(f"  {'*' if self.owner.get(a) == part else ' '} {a:05X} {self.variable(a) or '':32} "
                       + ", ".join(f"{k}: {n}" for k, n in sorted(kinds.items())))
        return "\n".join(out) + "\n"

    def owners(self):
        """{variable: part}. Each variable belongs to the part with the most instructions that name it."""
        uses = collections.defaultdict(collections.Counter)
        for site, fixup in self.image.fixups.items():
            if CODE <= site < CODE_END and fixup.target >= CONST_END:
                function = self.entries[bisect.bisect_right(self.entries, site) - 1]
                if function in self.facts["part"]:
                    uses[fixup.target][self.facts["part"][function]] += 1
        return {a: min(parts, key=lambda p: (-parts[p], p)) for a, parts in uses.items()}

    def ghidra_input(self):
        GHIDRA.mkdir(parents=True, exist_ok=True)
        code, data = self.image.objects
        flat = bytes(code.data) + bytes(DATA - CODE - len(code.data)) + bytes(data.data)
        (GHIDRA / "hst.bin").write_bytes(flat)
        lines = self.runtime_lines()
        for a in self.entries:
            if self.map.runtime(a):
                continue
            part = self.facts["part"].get(a, "")
            part = part if not ONLY or part in ONLY else ""
            regs = self.regs[a]
            count = regs + self.stack_bytes(a) // 4 if self.convention(a) == "watcall" else -1
            lines.append(f"{a:x}\t{self.convention(a)}\t{regs}\t{count}\t{self.name(a)}\t{part}\n")
        (GHIDRA / "functions.tsv").write_text("".join(lines))
        labels = [f"{a:x}\t{n}\n" for a, n in sorted(self.names.items()) if a >= DATA]
        (GHIDRA / "labels.tsv").write_text("".join(labels))

    def write_all(self):
        self.owner = self.owners()
        with (ROOT / "build/map/owners.csv").open("w", newline="") as file:
            writer = csv.writer(file, lineterminator="\n")
            writer.writerow(["address", "part"])
            writer.writerows([f"0x{a:05X}", p] for a, p in sorted(self.owner.items()))
        parts = collections.defaultdict(list)
        for f, part in self.facts["part"].items():
            parts[part].append(f)
        for part, functions in parts.items():
            if ONLY and part not in ONLY:
                continue
            functions.sort()
            folder = UNITS / part
            folder.mkdir(parents=True, exist_ok=True)
            (folder / "info.txt").write_text(self.info(part, functions))
            (folder / "code.asm").write_text(self.asm(functions))
        self.ghidra_input()
        print(f"{len(parts)} parts written to {UNITS.relative_to(ROOT)}")


if __name__ == "__main__":
    Export().write_all()
