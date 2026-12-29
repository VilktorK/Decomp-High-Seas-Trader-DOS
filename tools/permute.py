#!/usr/bin/env python3
"""Search for the source form of a function by random changes to its syntax tree.

    tools/box python3 tools/permute.py 0x22A10 0x38C77          # these functions
    tools/box python3 tools/permute.py --open game,library      # every open function, smallest difference first
    tools/box python3 tools/permute.py --open miles --rounds 150 --jobs 8
    tools/box python3 tools/permute.py 0x22A10 --file src/game/try/x/p22820.c     # best body in build/try/permute/

Each compile holds many variants of the function under other names, so one compile scores a whole generation. The
closest variants are kept and changed again. A variant whose bytes equal the original is correct by definition; it is
checked once more inside its whole part and, with --apply (the default), written into the part file when no matching
function of the part is lost. A change may alter what the C means: only the bytes decide.
"""
import argparse
import concurrent.futures
import copy
import csv
import difflib
import heapq
import os
import random
import re
import sys
from pathlib import Path

from pycparser import c_ast, c_generator, c_parser

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
import forms                                            # noqa: E402
import match                                            # noqa: E402
import omf                                              # noqa: E402
import compile_server                                   # noqa: E402
from compile_server import compile_c                    # noqa: E402
from join import blocks                                 # noqa: E402

VARIANTS, BEAM = 40, 8
compile_server.RANK = "z"
os.nice(5)
TYPES = [["char"], ["unsigned", "char"], ["short"], ["unsigned", "short"], ["int"], ["unsigned", "int"]]
COMMUTATIVE = {"+", "*", "&", "|", "^", "==", "!=", "&&", "||"}
MIRROR = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
NEGATE = {"<": ">=", ">=": "<", ">": "<=", "<=": ">", "==": "!=", "!=": "=="}
GENERATOR = c_generator.CGenerator()


def typedef_names(*more):
    names = {"FILE", "size_t", "va_list", "time_t", "clock_t", "uint8_t", "uint16_t", "uint32_t", "int8_t", "int16_t",
             "int32_t"}
    for header in [*(ROOT / "src").rglob("*.h"), *more]:
        text = header.read_text()
        names.update(re.findall(r"\}\s*(\w+)\s*;", text))
        names.update(re.findall(r"typedef\s[^;{()]*?\b(\w+)\s*(?:\[[^\]]*\])*;", text))
        names.update(re.findall(r"typedef[^;{]*\(\s*(?:__\w+\s*)?\*\s*(\w+)\s*\)", text))
    return sorted(names - {"char", "short", "int", "long", "unsigned", "signed", "float", "double", "void", "return", "break",
                           "continue", "else"})


def body_span(text, start):
    """(index of the opening brace, index behind the closing one) of the first body at or after START."""
    skip = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[{}]', re.DOTALL)
    depth, first = 0, None
    for found in skip.finditer(text, start):
        if found[0] == "{":
            depth += 1
            first = found.start() if first is None else first
        elif found[0] == "}":
            depth -= 1
            if depth == 0:
                return first, found.end()
    raise ValueError("no body")


REGISTER = re.compile(r"\b(?:e?[abcd]x|[abcd][hl]|e?[sd]i|e?bp)\b")


def skeleton(line):
    """An instruction without the choice of registers and stack slots."""
    line = REGISTER.sub(lambda m: "R" if m[0][0] == "e" else "B" if m[0][-1] in "hl" else "W", line)
    line = re.sub(r"\[esp(?: \+ (?:0x[0-9a-f]+|\d+))?\]", "[S]", line)
    return "push F" if re.fullmatch(r"push (?:0x[0-9a-f]+|\d+)", line) else line


def expanded(part, address, body):
    """The functions of the same file above ADDRESS that BODY calls: with -oe the compiler puts small ones in line."""
    out, called = [], set(re.findall(r"\b([A-Za-z_]\w*)\s*\(", body))
    for name, path in match.file_parts(part):
        text = path.read_text()
        types = [] if name == part else re.findall(r"^typedef struct \w* ?\{.*?^\} \w+;", text, re.MULTILINE | re.DOTALL)
        for found in re.finditer(r"/\* FUNCTION: HST 0x([0-9A-Fa-f]{8}) \*/", text):
            if int(found[1], 16) < address:
                opening, end = body_span(text, found.end())
                if match.declared_name(text[found.end():opening].strip() + "{") in called:
                    code = text[found.end():end]
                    out += [t for t in types if re.search(rf"\b{re.split(r'[ ;]+', t)[-2]}\b", code) and t not in out]
                    out.append(code)
    return "\n".join(out) + "\n"


class Target:
    def __init__(self, original, address, source=None):
        self.original, self.address = original, address
        self.length, _, self.part, self.area, _ = original.functions[address]
        paths = [ROOT / f"src/{self.area}/parts/{self.part}.c", *sorted((ROOT / "src" / self.area).glob("*.c"))]
        mark = re.compile(rf"/\* FUNCTION: HST 0x{address:08X} \*/", re.IGNORECASE)
        self.path = Path(source).resolve() if source else next(p for p in paths
                                                               if p.exists() and mark.search(p.read_text()))
        text = self.path.read_text()
        found = mark.search(text)
        opening, end = body_span(text, found.end())
        self.signature = text[found.end():opening].strip()
        self.name = match.declared_name(self.signature + "{")
        self.body = self.holder = text[opening:end]
        plain = re.sub(r"/\*.*?\*/|//[^\n]*", " ", self.body, flags=re.DOTALL)
        if re.search(r"^\s*#(?!line\b)|__asm|_asm\b", plain, re.MULTILINE):
            raise ValueError("preprocessor lines or assembly in the body")
        source = "".join(f"typedef int {n};\n" for n in typedef_names(self.path)) + "void permuted(void)\n" + plain
        self.tree = c_parser.CParser().parse(source).ext[-1].body
        prelude = []
        for block in blocks(text):
            here = mark.search(block)
            if here:
                prelude += block[:here.start()].split("\n")
            elif "FUNCTION: HST" in block:
                prelude += [l for l in block.split("FUNCTION: HST")[0].split("\n") if l.startswith("#")]
            else:
                prelude.append(block)
        included = max((i for i, b in enumerate(prelude) if re.search(r"^#include", b, re.MULTILINE)), default=-1) + 1
        prelude.insert(included, match.defined_above(self.part))
        self.prelude = f"#define FILE_{match.unit_of(self.part).upper()}\n" + "\n".join(prelude) + "\n"
        self.settings = match.settings_of(original, [address])
        if "-oe" in self.settings[1]:
            self.prelude += expanded(self.part, address, plain)
        raw = bytearray(original.image.read(address, self.length))
        for i in range(self.length):
            if address + i in original.image.fixups:
                raw[i:i + 4] = bytes(len(raw[i:i + 4]))
        self.theirs_bytes = self.mask_calls(bytes(raw))
        self.unset = unset_reads(self.tree)
        self.theirs = self.listing(bytes(raw), 0, self.length, lambda t: original.image.read(t, 120)
                                   if t in range(0x10000, 0x83500) else b"", address)

    def mask_calls(self, code):
        """The bytes with every displacement that depends on where the code lies set to zero."""
        out = bytearray(code)
        for ins in self.original.md.disasm(code, 0x100000):
            first, at = ins.bytes[0], ins.address - 0x100000
            far = first == 0xE9 or (first == 0x0F and 0x80 <= ins.bytes[1] <= 0x8F)
            if first == 0xE8 or (far and not 0 <= int(ins.op_str, 16) - 0x100000 < len(code)):
                out[at + ins.size - 4:at + ins.size] = bytes(4)
        return bytes(out)

    def listing(self, code, start, end, outside, base, open_jumps=False):
        """Instructions as text; a jump out of the function is replaced by the ending that it reaches. With OPEN_JUMPS
        such a jump stays, as a tuple of that ending, and settle() decides."""
        out = []
        for ins in self.original.md.disasm(code[start:end], base):
            jump = ins.mnemonic.startswith("j") or ins.mnemonic == "call"
            if ins.mnemonic == "jmp" and ins.op_str.startswith("0x") and not base <= int(ins.op_str, 16) < base + end - start:
                ending = []
                for more in self.original.md.disasm(outside(int(ins.op_str, 16)), int(ins.op_str, 16)):
                    ending.append(more.mnemonic if more.mnemonic.startswith(("j", "call"))
                                  else f"{more.mnemonic} {more.op_str}")
                    if more.mnemonic in ("ret", "jmp"):
                        break
                if open_jumps:
                    out.append(tuple(ending))
                else:
                    out += ending
                continue
            out.append(ins.mnemonic if jump else f"{ins.mnemonic} {ins.op_str}")
        return out

    def settle(self, listing):
        """A variant can jump into the middle of its neighbour where the original jumps inside itself, or holds the
        code itself. Each such jump counts as what agrees better."""
        places = [i for i, l in enumerate(listing) if isinstance(l, tuple)]
        if not places:
            return listing

        def flat(expanded):
            out = []
            for i, l in enumerate(listing):
                out += [l] if not isinstance(l, tuple) else l if i in expanded else ["jmp"]
            return out

        chosen = {i for i in places if i == len(listing) - 1}
        if len(places) > 12:
            return min((flat(chosen), flat(set(places))), key=self.distance)
        best = self.distance(flat(chosen))
        for i in places:
            cost = self.distance(flat(chosen ^ {i}))
            if cost < best:
                chosen, best = chosen ^ {i}, cost
        return flat(chosen)

    def score(self, raw, listing):
        if raw == self.theirs_bytes:
            return 0
        if listing == self.theirs:
            return 1
        matcher = difflib.SequenceMatcher(None, self.theirs, listing, autojunk=False)
        differing = sum(max(i2 - i1, j2 - j1) for t, i1, i2, j1, j2 in matcher.get_opcodes() if t != "equal")
        return 2 + 64 * differing + min(63, abs(len(raw) - len(self.theirs_bytes)))

    def judge(self, raw, listing):
        """(cost, instructions as a key). A missing or extra instruction costs 20, a wrong register 3, a wrong stack
        slot 1, so a search sees which half of the problem a form solves."""
        if raw == self.theirs_bytes:
            return 0, hash(tuple(self.theirs))
        listing = self.settle(listing)
        return self.distance(listing), hash(tuple(listing))

    def distance(self, listing):
        if listing == self.theirs:
            return 1
        ours, theirs = listing, self.theirs
        start = 0
        while start < min(len(ours), len(theirs)) and ours[start] == theirs[start]:
            start += 1
        end = 0
        while end < min(len(ours), len(theirs)) - start and ours[-1 - end] == theirs[-1 - end]:
            end += 1
        ours, theirs = ours[start:len(ours) - end], theirs[start:len(theirs) - end]
        a, b = [skeleton(l) for l in theirs], [skeleton(l) for l in ours]
        cost, pairs = 2, set()
        for tag, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes():
            if tag != "equal":
                cost += 20 * max(i2 - i1, j2 - j1)
                continue
            for x, y in zip(theirs[i1:i2], ours[j1:j2]):
                if x != y:
                    r, q = REGISTER.findall(x), REGISTER.findall(y)
                    cost += 3 if r != q else 1
                    pairs.update((m, n) for m, n in zip(r, q) if m != n)
        return cost + 2 * len(pairs)

    def evaluate(self, bodies, folder, tag="", judge=None):
        """The score of each body, or None for one that does not compile."""
        scores = [None] * len(bodies)
        live = list(range(len(bodies)))
        signature = re.compile(rf"\b{self.name}\b(?=\s*\()")
        for _ in range(3):
            # The original often ends in the ending of an earlier function, so a copy stands in front of the variants.
            holder = signature.sub(f"{self.name}__first", self.signature, count=1) + "\n" + self.holder + "\n"
            text = [self.prelude, holder]
            spans, line = {}, self.prelude.count("\n") + holder.count("\n") + 1
            for i in live:
                piece = signature.sub(f"{self.name}__v{i}", self.signature, count=1) + "\n" + bodies[i] + "\n"
                spans[i] = (line, line + piece.count("\n"))
                line += piece.count("\n")
                text.append(piece)
            path = folder / f"p{os.getpid() % 10000000}{tag}.c"     # another search may use this folder
            path.write_text("".join(text))
            data, messages = compile_c(path, *[self.settings[0], self.settings[1].split()])
            if data is not None:
                break
            bad = {i for n in re.findall(rf"{path.name}\((\d+)\): Error!", messages)
                   for i, (a, b) in spans.items() if a <= int(n) < b}
            if not bad:
                return scores
            live = [i for i in live if i not in bad]
        else:
            return scores
        module = omf.parse(data)[0]
        segment = next(s for s in module.segments if s.name == "_TEXT")
        index = module.segments.index(segment)
        code = bytearray(segment.data)
        for fixup in segment.fixups:
            if not fixup.self_relative:
                code[fixup.offset:fixup.offset + 4] = bytes(len(code[fixup.offset:fixup.offset + 4]))
        code = bytes(code)
        publics = sorted((p.offset, p.name) for p in module.publics if p.segment == index)
        for n, (offset, symbol) in enumerate(publics):
            found = re.search(rf"{self.name}__v(\d+)", symbol)
            if not found:
                continue
            end = publics[n + 1][0] if n + 1 < len(publics) else len(code)
            end -= self.original.functions.get(self.address, (0, 0))[1] if n + 1 < len(publics) else 0
            listing = self.listing(code, offset, end, lambda t: code[t:t + 120], offset, open_jumps=judge is not None)
            while len(listing) > len(self.theirs) and listing[-1] in ("nop", "mov eax, eax", "add byte ptr [eax], al"):
                listing.pop()
            scores[int(found[1])] = (judge or self.score)(self.mask_calls(code[offset:offset + min(end - offset, self.length)]),
                                               listing)
        return scores


# -- reads of locals that no path has set ------------------------------------------------------------

def unset_reads(tree):
    """Names of scalar locals that are read on some path before an assignment. A variant must not add one: the
    compiler may give the same bytes, but the C would mean something else to another compiler."""
    scalars, bad = set(), set()
    for node, _, _ in walk(tree):
        if isinstance(node, c_ast.Decl) and isinstance(node.type, (c_ast.TypeDecl, c_ast.PtrDecl)) \
                and not isinstance(getattr(node.type, "type", None), (c_ast.Struct, c_ast.Union)):
            scalars.add(node.name)

    def visit(node, known):
        if node is None:
            return known
        if isinstance(node, c_ast.ID):
            if node.name in scalars and node.name not in known:
                bad.add(node.name)
        elif isinstance(node, c_ast.Assignment) and isinstance(node.lvalue, c_ast.ID):
            known = visit(node.rvalue, known)
            if node.op != "=":
                visit(node.lvalue, known)
            known = known | {node.lvalue.name}
        elif isinstance(node, c_ast.UnaryOp) and node.op == "&" and isinstance(node.expr, c_ast.ID):
            known = known | {node.expr.name}
        elif isinstance(node, c_ast.Decl):
            if node.init is not None:
                known = visit(node.init, known) | {node.name}
        elif isinstance(node, (c_ast.If, c_ast.TernaryOp)):
            known = visit(node.cond, known)
            known = visit(node.iftrue, known) & visit(node.iffalse, known)
        elif isinstance(node, c_ast.For):
            known = visit(node.cond, visit(node.init, known))
            visit(node.next, visit(node.stmt, known))
            if node.cond is None:
                known = visit(node.stmt, known)
        elif isinstance(node, c_ast.While):
            known = visit(node.cond, known)
            visit(node.stmt, known)
        elif isinstance(node, c_ast.DoWhile):
            known = visit(node.cond, visit(node.stmt, known))
        else:
            for _, child in node.children():
                known = visit(child, known)
        return known

    visit(tree, frozenset())
    return bad


# -- changes to the tree ------------------------------------------------------------------------------

def views():
    """{(int, shift): char or short}: a signed char at X + 3 reads as the int at X shifted right 24, and a short at
    X + 2 as the int shifted right 16. Both spellings compile alike alone and differently in a larger function."""
    found = {}
    for area in ("game", "library", "miles"):
        path = ROOT / f"data/symbols/{area}.csv"
        if path.exists():
            with path.open(newline="") as file:
                found.update({int(r["address"], 16): r["name"] for r in csv.DictReader(file) if r["kind"] == "global"})
    return {(name, shift): found[a + up] for a, name in found.items() for shift, up in ((24, 3), (16, 2))
            if a + up in found}


VIEWS = views()
NARROW = {target: (wide, shift) for (wide, shift), target in VIEWS.items()}

def walk(node):
    """(node, parent, slot) of every node below NODE; slot is an attribute name or (list name, index)."""
    for name, child in node.children():
        found = re.fullmatch(r"(\w+)\[(\d+)\]", name)
        yield child, node, (found[1], int(found[2])) if found else name
        yield from walk(child)


def put(parent, slot, value):
    if isinstance(slot, tuple):
        getattr(parent, slot[0])[slot[1]] = value
    else:
        setattr(parent, slot, value)


def simple(name):
    return c_ast.ID(name)


def shift_amount(node):
    return int(node.right.value, 0) if isinstance(node.right, c_ast.Constant) and node.right.type == "int" else None


def mutate(tree, rng):
    """One random change in place. Returns False when the chosen kind has no place here."""
    nodes = list(walk(tree))
    compounds = [n for n, _, _ in nodes if isinstance(n, c_ast.Compound) and n.block_items]
    compounds.append(tree)
    locals_ = [(n, p, s) for n, p, s in nodes if isinstance(n, c_ast.Decl)]
    kind = rng.choice(["swap", "swap", "mirror", "negate", "order", "order", "order", "type", "type", "assign", "step",
                       "hoist", "hoist", "inline", "inline", "statements", "cast", "uncast", "shift", "loop", "init",
                       "split", "ternary", "truth", "chain", "scope", "detour", "merge", "view", "view"])

    def pick(found):
        return rng.choice(found) if found else None

    if kind == "swap":
        chosen = pick([n for n, _, _ in nodes if isinstance(n, c_ast.BinaryOp) and n.op in COMMUTATIVE])
        if chosen:
            chosen.left, chosen.right = chosen.right, chosen.left
    elif kind == "mirror":
        chosen = pick([n for n, _, _ in nodes if isinstance(n, c_ast.BinaryOp) and n.op in MIRROR])
        if chosen:
            chosen.left, chosen.right, chosen.op = chosen.right, chosen.left, MIRROR[chosen.op]
    elif kind == "negate":
        chosen = pick([n for n, _, _ in nodes if isinstance(n, c_ast.If) and n.iffalse is not None])
        if chosen:
            cond = chosen.cond
            if isinstance(cond, c_ast.BinaryOp) and cond.op in NEGATE:
                cond.op = NEGATE[cond.op]
            elif isinstance(cond, c_ast.UnaryOp) and cond.op == "!":
                chosen.cond = cond.expr
            else:
                chosen.cond = c_ast.UnaryOp("!", cond)
            chosen.iftrue, chosen.iffalse = chosen.iffalse, chosen.iftrue
    elif kind == "order":
        chosen = pick([c for c in compounds if sum(isinstance(i, c_ast.Decl) for i in c.block_items) > 1])
        if chosen:
            places = [i for i, item in enumerate(chosen.block_items) if isinstance(item, c_ast.Decl)]
            a, b = rng.sample(places, 2)
            chosen.block_items[a], chosen.block_items[b] = chosen.block_items[b], chosen.block_items[a]
    elif kind == "type":
        chosen = pick([n for n, _, _ in locals_ if isinstance(n.type, c_ast.TypeDecl)
                       and isinstance(n.type.type, c_ast.IdentifierType) and n.type.type.names in TYPES])
        if chosen:
            chosen.type.type = c_ast.IdentifierType(list(rng.choice(TYPES)))
    elif kind == "assign":
        chosen = pick([n for n, _, _ in nodes if isinstance(n, c_ast.Assignment)])
        if chosen is None:
            return False
        if chosen.op != "=":
            left, right = copy.deepcopy(chosen.lvalue), chosen.rvalue
            if rng.random() < 0.5 and chosen.op[:-1] in COMMUTATIVE:
                left, right = right, left
            chosen.rvalue, chosen.op = c_ast.BinaryOp(chosen.op[:-1], left, right), "="
        elif isinstance(chosen.rvalue, c_ast.BinaryOp) and chosen.rvalue.op in ("+", "-", "*", "&", "|", "^", "<<", ">>"):
            target, value = GENERATOR.visit(chosen.lvalue), chosen.rvalue
            if GENERATOR.visit(value.left) == target:
                chosen.op, chosen.rvalue = value.op + "=", value.right
            elif GENERATOR.visit(value.right) == target and value.op in COMMUTATIVE:
                chosen.op, chosen.rvalue = value.op + "=", value.left
            else:
                return False
    elif kind == "step":
        found = []
        for n, p, s in nodes:
            if isinstance(p, (c_ast.Compound, c_ast.For)) and s != "cond":
                if isinstance(n, c_ast.UnaryOp) and n.op in ("p++", "++", "p--", "--"):
                    found.append((n, p, s))
                elif isinstance(n, c_ast.Assignment) and n.op in ("+=", "-=") and GENERATOR.visit(n.rvalue) == "1":
                    found.append((n, p, s))
        chosen = pick(found)
        if chosen:
            n, p, s = chosen
            expr = n.expr if isinstance(n, c_ast.UnaryOp) else n.lvalue
            up = n.op in ("p++", "++", "+=")
            put(p, s, rng.choice([c_ast.UnaryOp("p++" if up else "p--", expr), c_ast.UnaryOp("++" if up else "--", expr),
                                  c_ast.Assignment("+=" if up else "-=", expr, c_ast.Constant("int", "1"))]))
    elif kind == "hoist":
        chosen = pick([c for c in compounds if c.block_items])
        if chosen is None:
            return False
        places = [i for i, item in enumerate(chosen.block_items)
                  if isinstance(item, (c_ast.Assignment, c_ast.If, c_ast.FuncCall, c_ast.Return))]
        at = pick(places)
        if at is None:
            return False
        statement = chosen.block_items[at]
        root = statement.cond if isinstance(statement, c_ast.If) else statement
        inner = [(n, p, s) for n, p, s in walk(root)
                 if isinstance(n, (c_ast.BinaryOp, c_ast.ArrayRef, c_ast.StructRef, c_ast.Cast))
                 and not (isinstance(p, c_ast.Assignment) and s == "lvalue") and not isinstance(p, c_ast.UnaryOp)]
        sub = pick(inner)
        if sub is None:
            return False
        name = f"held{sum(1 for n, _, _ in locals_ if str(n.name).startswith('held'))}"
        base = c_ast.IdentifierType(list(rng.choice([["int"], ["int"], ["int"], ["unsigned", "int"], ["char"],
                                                       ["short"]])))
        put(sub[1], sub[2], simple(name))
        declaration = c_ast.Decl(name, [], [], [], [], c_ast.TypeDecl(name, [], None, base), None, None)
        chosen.block_items.insert(at, c_ast.Assignment("=", simple(name), sub[0]))
        holder = chosen if rng.random() < 0.4 else tree
        holder.block_items.insert(rng.randint(0, sum(isinstance(i, c_ast.Decl) for i in holder.block_items)),
                                  declaration)
    elif kind == "inline":
        found = [(c, i) for c in compounds for i, item in enumerate(c.block_items or [])
                 if isinstance(item, c_ast.Assignment) and item.op == "=" and isinstance(item.lvalue, c_ast.ID)
                 and any(n.name == item.lvalue.name for n, _, _ in locals_)]
        chosen = pick(found)
        if chosen is None:
            return False
        compound, at = chosen
        statement = compound.block_items.pop(at)
        name, uses = statement.lvalue.name, 0
        for item in compound.block_items[at:]:
            if isinstance(item, c_ast.Assignment) and isinstance(item.lvalue, c_ast.ID) and item.lvalue.name == name:
                break
            for n, p, s in list(walk(item)):
                if isinstance(n, c_ast.ID) and n.name == name and not (isinstance(p, c_ast.Assignment) and s == "lvalue"):
                    put(p, s, copy.deepcopy(statement.rvalue))
                    uses += 1
        if not uses:
            return False
        others = [n for n, _, _ in walk(tree) if isinstance(n, c_ast.ID) and n.name == name]
        if not others:
            for c in compounds:
                c.block_items = [i for i in c.block_items if not (isinstance(i, c_ast.Decl) and i.name == name)]
    elif kind == "statements":
        chosen = pick([c for c in compounds if len(c.block_items or []) > 1])
        if chosen:
            places = [i for i in range(len(chosen.block_items) - 1)
                      if not isinstance(chosen.block_items[i], c_ast.Decl)]
            i = pick(places)
            if i is None:
                return False
            chosen.block_items[i], chosen.block_items[i + 1] = chosen.block_items[i + 1], chosen.block_items[i]
    elif kind == "cast":
        chosen = pick([(n, p, s) for n, p, s in nodes if isinstance(n, (c_ast.ID, c_ast.ArrayRef, c_ast.StructRef,
                                                                        c_ast.BinaryOp))
                       and not (isinstance(p, c_ast.Assignment) and s == "lvalue")
                       and not isinstance(p, (c_ast.UnaryOp, c_ast.Cast, c_ast.FuncCall, c_ast.StructRef))
                       and not (isinstance(p, c_ast.ArrayRef) and s == "name")])
        if chosen:
            n, p, s = chosen
            base = c_ast.IdentifierType(list(rng.choice(TYPES)))
            put(p, s, c_ast.Cast(c_ast.Typename(None, [], None, c_ast.TypeDecl(None, [], None, base)), n))
    elif kind == "uncast":
        chosen = pick([(n, p, s) for n, p, s in nodes if isinstance(n, c_ast.Cast)])
        if chosen:
            put(chosen[1], chosen[2], chosen[0].expr)
    elif kind == "shift":
        found = [(n, p, s) for n, p, s in nodes if isinstance(n, c_ast.BinaryOp) and n.op in (">>", "<<")
                 and shift_amount(n) is not None]
        chosen = pick(found)
        if chosen is None:
            return False
        n = chosen[0]
        amount = shift_amount(n)
        if isinstance(n.left, c_ast.BinaryOp) and n.left.op == n.op and shift_amount(n.left) is not None:
            n.right = c_ast.Constant("int", str(amount + shift_amount(n.left)))
            n.left = n.left.left
        elif amount > 1:
            first = rng.choice([amount - 1, 24 if 24 < amount else 16 if 16 < amount else 1])
            n.left = c_ast.BinaryOp(n.op, n.left, c_ast.Constant("int", str(first)))
            n.right = c_ast.Constant("int", str(amount - first))
    elif kind == "loop":
        found = [(c, i) for c in compounds for i, item in enumerate(c.block_items or []) if isinstance(item, c_ast.For)]
        chosen = pick(found)
        if chosen is None:
            return False
        compound, at = chosen
        loop = compound.block_items[at]
        if isinstance(loop.init, c_ast.DeclList) or loop.cond is None:
            return False
        inner = list(loop.stmt.block_items or []) if isinstance(loop.stmt, c_ast.Compound) else [loop.stmt]
        inner += [loop.next] if loop.next is not None else []
        body = c_ast.Compound(inner)
        new = (c_ast.While(loop.cond, body) if rng.random() < 0.5
               else c_ast.If(copy.deepcopy(loop.cond), c_ast.Compound([c_ast.DoWhile(loop.cond, body)]), None))
        compound.block_items[at:at + 1] = ([loop.init] if loop.init is not None else []) + [new]
    elif kind == "init":
        chosen = pick([(n, p, s) for n, p, s in locals_ if n.init is not None and isinstance(p, c_ast.Compound)
                       and not isinstance(n.init, c_ast.InitList) and isinstance(s, tuple)])
        if chosen is None:
            return False
        n, p, s = chosen
        declarations = sum(isinstance(i, c_ast.Decl) for i in p.block_items)
        p.block_items.insert(declarations, c_ast.Assignment("=", simple(n.name), n.init))
        n.init = None
    elif kind == "split":
        found = [(c, i) for c in compounds for i, item in enumerate(c.block_items or [])
                 if isinstance(item, c_ast.Assignment) and item.op == "=" and isinstance(item.lvalue, c_ast.ID)
                 and isinstance(item.rvalue, c_ast.BinaryOp) and item.rvalue.op in ("+", "-", "*", "&", "|", "<<", ">>")]
        chosen = pick(found)
        if chosen is None:
            return False
        compound, at = chosen
        item = compound.block_items[at]
        value = item.rvalue
        compound.block_items[at:at + 1] = [
            c_ast.Assignment("=", item.lvalue, value.left),
            c_ast.Assignment(value.op + "=", copy.deepcopy(item.lvalue), value.right)]
    elif kind == "ternary":
        found = []
        for n, p, s in nodes:
            if isinstance(n, c_ast.If) and n.iffalse is not None:
                a, b = n.iftrue, n.iffalse
                a = a.block_items[0] if isinstance(a, c_ast.Compound) and len(a.block_items or []) == 1 else a
                b = b.block_items[0] if isinstance(b, c_ast.Compound) and len(b.block_items or []) == 1 else b
                if (isinstance(a, c_ast.Assignment) and isinstance(b, c_ast.Assignment) and a.op == b.op == "="
                        and GENERATOR.visit(a.lvalue) == GENERATOR.visit(b.lvalue)):
                    found.append((p, s, c_ast.Assignment("=", a.lvalue, c_ast.TernaryOp(n.cond, a.rvalue, b.rvalue))))
            if isinstance(n, c_ast.Assignment) and n.op == "=" and isinstance(n.rvalue, c_ast.TernaryOp):
                t = n.rvalue
                found.append((p, s, c_ast.If(t.cond, c_ast.Assignment("=", n.lvalue, t.iftrue),
                                             c_ast.Assignment("=", copy.deepcopy(n.lvalue), t.iffalse))))
        chosen = pick(found)
        if chosen:
            put(*chosen)
    elif kind == "truth":
        found = [(n.cond, n, "cond") for n, _, _ in nodes if isinstance(n, (c_ast.If, c_ast.While, c_ast.TernaryOp))]
        chosen = pick(found)
        if chosen is None:
            return False
        cond, parent, slot = chosen
        if isinstance(cond, c_ast.BinaryOp) and cond.op == "!=" and GENERATOR.visit(cond.right) == "0":
            put(parent, slot, cond.left)
        elif isinstance(cond, c_ast.BinaryOp) and cond.op == "==" and GENERATOR.visit(cond.right) == "0":
            put(parent, slot, c_ast.UnaryOp("!", cond.left))
        elif isinstance(cond, c_ast.UnaryOp) and cond.op == "!":
            put(parent, slot, c_ast.BinaryOp("==", cond.expr, c_ast.Constant("int", "0")))
        elif not (isinstance(cond, c_ast.BinaryOp) and cond.op in NEGATE):
            put(parent, slot, c_ast.BinaryOp("!=", cond, c_ast.Constant("int", "0")))
    elif kind == "chain":
        found = []
        for c in compounds:
            for i, item in enumerate(c.block_items or []):
                if isinstance(item, c_ast.Assignment) and item.op == "=":
                    if isinstance(item.rvalue, c_ast.Assignment):
                        found.append((c, i, "break"))
                    following = c.block_items[i + 1] if i + 1 < len(c.block_items) else None
                    if (isinstance(following, c_ast.Assignment) and following.op == "="
                            and GENERATOR.visit(following.rvalue) == GENERATOR.visit(item.rvalue)):
                        found.append((c, i, "join"))
        chosen = pick(found)
        if chosen is None:
            return False
        c, i, what = chosen
        item = c.block_items[i]
        if what == "break":
            inner = item.rvalue
            item.rvalue = inner.rvalue
            c.block_items[i:i + 1] = [inner, c_ast.Assignment("=", item.lvalue, copy.deepcopy(inner.rvalue))]
        else:
            following = c.block_items.pop(i + 1)
            item.rvalue = c_ast.Assignment("=", following.lvalue, item.rvalue)
    elif kind == "detour":
        # A copy through another local keeps the compiler from folding two operations or reusing a register.
        names = {n.name for n, _, _ in locals_}
        found = [(c, i, n, p, s) for c in compounds for i, item in enumerate(c.block_items or [])
                 if isinstance(item, c_ast.Assignment)
                 for n, p, s in walk(item) if isinstance(n, c_ast.ID) and n.name in names
                 and not (isinstance(p, c_ast.Assignment) and s == "lvalue")]
        chosen = pick(found)
        if chosen is None:
            return False
        compound, at, n, p, s = chosen
        name = f"copy{sum(1 for m in names if str(m).startswith('copy'))}"
        put(p, s, simple(name))
        base = c_ast.IdentifierType(["int"])
        compound.block_items.insert(at, c_ast.Assignment("=", simple(name), n))
        tree.block_items.insert(rng.randint(0, sum(isinstance(i, c_ast.Decl) for i in tree.block_items)),
                                c_ast.Decl(name, [], [], [], [], c_ast.TypeDecl(name, [], None, base), None, None))
    elif kind == "merge":
        # The original may have used one variable for two purposes.
        declared = {n.name: GENERATOR.visit(n.type) for n, _, _ in locals_ if isinstance(n.type, c_ast.TypeDecl)}
        twins = [(a, b) for a in declared for b in declared
                 if a != b and declared[a].replace(a, "?") == declared[b].replace(b, "?")]
        chosen = pick(twins)
        if chosen is None:
            return False
        gone, kept = chosen
        for n, _, _ in nodes:
            if isinstance(n, c_ast.ID) and n.name == gone:
                n.name = kept
        for c in compounds:
            c.block_items = [i for i in c.block_items or [] if not (isinstance(i, c_ast.Decl) and i.name == gone)]
    elif kind == "view":
        found = []
        for n, p, s in nodes:
            if (isinstance(n, c_ast.BinaryOp) and n.op == ">>" and isinstance(n.left, c_ast.ID)
                    and (n.left.name, shift_amount(n)) in VIEWS):
                found.append((p, s, simple(VIEWS[n.left.name, shift_amount(n)])))
            elif isinstance(n, c_ast.ID) and n.name in NARROW and not (
                    isinstance(p, c_ast.Assignment) and s == "lvalue") and not isinstance(p, c_ast.UnaryOp):
                wide, shift = NARROW[n.name]
                found.append((p, s, c_ast.BinaryOp(">>", simple(wide), c_ast.Constant("int", str(shift)))))
        chosen = pick(found)
        if chosen is None:
            return False
        put(*chosen)
    elif kind == "scope":
        chosen = pick([(c, i) for c in compounds for i, item in enumerate(c.block_items or [])
                       if isinstance(item, c_ast.Decl) and item.init is None])
        if chosen is None:
            return False
        compound, at = chosen
        declaration = compound.block_items[at]
        holding = [c for c in compounds if c is not compound
                   and any(isinstance(n, c_ast.ID) and n.name == declaration.name for n, _, _ in walk(c))]
        target = pick(holding) if compound is tree and rng.random() < 0.7 else tree
        if target is None or target is compound:
            return False
        compound.block_items.pop(at)
        target.block_items.insert(0, declaration)
    return True


def render(tree):
    return GENERATOR.visit(tree)


def search(address, rounds, seed, source=None):
    """(address, best score, body or None, note) for one function."""
    original = match.Original()
    try:
        target = Target(original, address, source)
    except Exception as error:                  # noqa: BLE001
        return address, None, None, f"cannot permute: {type(error).__name__}: {str(error)[:120]}"
    rng = random.Random(seed ^ address)
    folder = ROOT / f"build/try/permute/{address:05X}{'-copy' if source else ''}"
    folder.mkdir(parents=True, exist_ok=True)
    first = target.evaluate([target.body, render(target.tree)], folder)
    if first[1] is None:
        return address, first[0], None, "the regenerated body does not compile"
    beam = [(first[1], 0, target.tree, render(target.tree))]
    seen = {beam[0][3]}
    start, stale, serial = first[0] if first[0] is not None else first[1], 0, 0
    for _ in range(rounds):
        trees, bodies = [], []
        for _ in range(VARIANTS * 3):
            if len(bodies) == VARIANTS:
                break
            parent = beam[min(int(rng.expovariate(0.7)), len(beam) - 1)][2]
            tree = copy.deepcopy(parent)
            done = 0
            for _ in range(rng.choice([1, 1, 1, 2, 2, 3, 4])):
                try:
                    done += bool(mutate(tree, rng))
                except (AttributeError, TypeError, ValueError, IndexError):
                    pass
            if not done or unset_reads(tree) - target.unset:
                continue
            body = render(tree)
            if body in seen:
                continue
            seen.add(body)
            trees.append(tree)
            bodies.append(body)
        if not bodies:
            break
        best = beam[0][0]
        for tree, body, score in zip(trees, bodies, target.evaluate(bodies, folder)):
            if score is not None:
                serial += 1
                beam.append((score, -serial, tree, body))           # among equals the newest goes first
        beam = sorted(beam, key=lambda b: b[:2])[:BEAM]
        if beam[0][0] <= 1:          # 1: equal instructions; apply() compiles the whole part and settles it
            return address, beam[0][0], beam[0][3], f"from score {start} after {len(seen)} variants"
        stale = 0 if beam[0][0] < best else stale + 1
        if stale > rounds // 2:
            break
    return address, beam[0][0], beam[0][3], f"from score {start}, {len(seen)} variants"


def climb(address, budget, source=None, threads=3, start=None):
    """Best first through tools/forms.py: every form one step from the best body, then from the next best.
    Returns the same as search()."""
    original = match.Original()
    try:
        target = Target(original, address, source)
        if start:
            target.body = Path(start).read_text()
        typedefs = typedef_names(target.path)
        first_forms = forms.Body(target.body, target.signature, typedefs)
    except Exception as error:                  # noqa: BLE001
        return address, None, None, f"cannot climb: {type(error).__name__}: {str(error)[:120]}"
    folder = ROOT / f"build/try/permute/{address:05X}{'-copy' if source or start else ''}"
    folder.mkdir(parents=True, exist_ok=True)
    body = forms.show(first_forms.tree)
    first = target.evaluate([body], folder, judge=target.judge)[0]
    if first is None:
        return address, None, None, "the regenerated body does not compile"
    best, spent, serial, seen, codes = (first[0], body, ()), 1, 0, {body}, {first[1]}
    queue = [(first[0], 0, body, ())]
    seeds = [t for t in forms.plainer(body, target.signature, typedefs) if t != body]
    for text, result in zip(seeds, target.evaluate(seeds, folder, judge=target.judge) if seeds else []):
        seen.add(text)
        if result is not None:
            serial += 1
            queue.append((max(2, min(result[0], first[0]) - 1), serial, text, ("plain",)))     # each gets its turn
            if result[0] < best[0]:
                best = result[0], text, ("plain",)
    heapq.heapify(queue)
    wide = target.length < 600
    size = max(4, min(150, 60000 // max(target.length, 1)))
    import diagnose                             # here, because diagnose.py uses this file
    diagnosed, rules = None, ()
    with concurrent.futures.ThreadPoolExecutor(threads) as pool:
        while queue and spent < budget and best[0] > 1:
            cost_here, _, body, path = heapq.heappop(queue)
            if best[1] != diagnosed:            # the deciding rule changes with the best form
                diagnosed = best[1]
                verdict = diagnose.diagnose(target, diagnosed)
                rules = diagnose.PASSES[verdict[0]][1] if verdict else ()
            try:
                found = [(rule, text) for rule, text in forms.neighbours(body, target.signature, typedefs, wide, rules)
                         if text not in seen]
            except Exception as error:          # noqa: BLE001
                print(f"0x{address:05X} {type(error).__name__}: {error}", file=sys.stderr)
                continue
            for i in range(0, len(found), size * threads):
                chunk = found[i:i + size * threads]
                seen.update(text for _, text in chunk)
                batches = [chunk[k:k + size] for k in range(0, len(chunk), size)]
                before = best[0]
                jobs = [pool.submit(target.evaluate, [t for _, t in b], folder, f"-{k}", target.judge)
                        for k, b in enumerate(batches)]
                for batch, job in zip(batches, jobs):
                    for (rule, text), result in zip(batch, job.result()):
                        spent += 1
                        if result is None:
                            continue
                        cost, key = result
                        serial += 1
                        known = key in codes    # the same code: only a step to something else
                        codes.add(key)
                        if cost < best[0]:
                            best = cost, text, (*path, rule)
                        heapq.heappush(queue, (cost + (4 if known else 0) + len(path), serial, text, (*path, rule)))
                if best[0] <= 1 or spent >= budget:
                    break
                if best[0] < before - 1 and i + size * threads < len(found):
                    serial += 1                 # go on from the better form; the rest of this one waits
                    heapq.heappush(queue, (cost_here, serial, body, path))
                    break
            queue = heapq.nsmallest(400, queue)
            heapq.heapify(queue)
    if 1 < best[0] <= 60:                       # the instructions agree: search the order of the declarations
        near = [(c, t, w) for c, _, t, w in heapq.nsmallest(6, queue) if c <= best[0] + 12]
        near = [best] + [n for n in near if n[1] != best[1]][:3]
        with concurrent.futures.ThreadPoolExecutor(threads) as pool:
            for _, body, path in near:
                every = list(forms.orders(body, target.signature, typedefs, 5040, random.Random(address)))
                for i in range(0, len(every), size * threads):
                    batches = [every[k:k + size] for k in range(i, min(i + size * threads, len(every)), size)]
                    jobs = [pool.submit(target.evaluate, b, folder, f"-{k}", target.judge) for k, b in enumerate(batches)]
                    for batch, job in zip(batches, jobs):
                        for text, result in zip(batch, job.result()):
                            spent += 1
                            if result is not None and result[0] < best[0]:
                                best = result[0], text, (*path, "orders")
                    if best[0] <= 1:
                        break
                if best[0] <= 1:
                    break
    if best[0] <= 1:
        best = best[0], tidy(target, best[1], folder, typedefs), best[2]
    return address, best[0], best[1], f"from cost {first[0]}, {spent} variants, by {' '.join(best[2]) or 'nothing'}"


def tidy(target, body, folder, typedefs):
    """BODY without the casts and extra locals that its match does not need."""
    def ugly(text):
        casts = len(re.findall(r"\((?:unsigned |signed )?(?:char|short|int)\)", text))
        extra = len(set(re.findall(r"\b(?:held|own|copy)\d+\b", text)))
        return 40 * casts + 60 * extra + len(re.sub(r"[\s()]", "", text)) / 10

    while True:
        found = [t for r, t in forms.neighbours(body, target.signature, typedefs, wide=True)
                 if r in ("cast", "inline", "merge", "sum", "order", "chain", "exit", "loop") and ugly(t) < ugly(body)]
        found.sort(key=ugly)
        for i in range(0, min(len(found), 400), 100):
            scores = target.evaluate(found[i:i + 100], folder, "-tidy", target.judge)
            good = [t for t, s in zip(found[i:i + 100], scores) if s is not None and s[0] <= 1]
            if good:
                body = good[0]
                break
        else:
            return body


def apply(original, address, body):
    """Write BODY into the part when the function then matches and the part loses none. True when written."""
    target = Target(original, address)
    path = target.path
    text = path.read_text()
    mark = re.search(rf"/\* FUNCTION: HST 0x{address:08X} \*/", text, re.IGNORECASE)
    opening, end = body_span(text, mark.end())
    good = ("match", "tail")
    before = {a for a, c in match.compare_file(original, path)[0].items() if c.status in good}
    forms.TYPEDEFS[:] = typedef_names(path)
    path.write_text(text[:opening] + forms.pretty(body, text[opening:end]) + text[end:])
    results = match.compare_file(original, path)[0]
    after = {a for a, c in results.items() if c.status in good}
    if address in after and before <= after:
        match.store(original, results)
        return True
    path.write_text(text)
    return False


def open_functions(areas):
    out = []
    for area in areas:
        for path in (ROOT / "data/results" / area).glob("*.csv"):
            with path.open(newline="") as file:
                out += [int(r["address"], 16) for r in csv.DictReader(file) if r["status"] in ("code", "operand")]
    return out


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("functions", nargs="*")
    parser.add_argument("--open", help="every open function of these areas, comma-separated")
    parser.add_argument("--rounds", type=int, default=60, help="of the random search")
    parser.add_argument("--climb", type=int, metavar="VARIANTS", help="best first through tools/forms.py, this many forms")
    parser.add_argument("--start", help="with --climb: a file with the body to start from")
    parser.add_argument("--jobs", type=int, default=12)
    parser.add_argument("--seed", type=int, default=1)
    parser.add_argument("--no-apply", dest="apply", action="store_false")
    parser.add_argument("--file", help="search from the body in this copy of the part; nothing is written into it")
    args = parser.parse_args()
    if args.file:
        args.apply = False
    original = match.Original()
    addresses = [int(a, 16) for a in args.functions]
    if args.open:
        addresses += sorted(open_functions(args.open.split(",")), key=lambda a: original.functions[a][0])
    matched = []
    with concurrent.futures.ProcessPoolExecutor(args.jobs) as pool:
        futures = [pool.submit(climb, a, args.climb, args.file, start=args.start) if args.climb else
                   pool.submit(search, a, args.rounds, args.seed, args.file) for a in addresses]
        for future in concurrent.futures.as_completed(futures):
            address, score, body, note = future.result()
            state = f"score {score}"
            if score is not None and score <= 1:
                if not args.apply:
                    state = "MATCH" if score == 0 else "same instructions"
                elif apply(original, address, body):
                    state = "MATCH, written"
                    matched.append(address)
                else:
                    state = "close, but not a match in its part"
            if body is not None:
                (ROOT / f"build/try/permute/{address:05X}{'-copy' if args.file else ''}/best.c").write_text(body)
            print(f"0x{address:05X} {state}: {note}", flush=True)
    print(f"{len(matched)} of {len(addresses)} functions matched")


if __name__ == "__main__":
    main()
