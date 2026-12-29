"""Every C form that is one step away from a function body, by the rules of docs/codegen.md.

`neighbours(body, signature)` yields (rule, new body). A rule names the decision of the compiler that the form can
switch: the order of evaluation, which values exist and how often they are used (the register allocator), the order of
the declarations (stack slots and ties of the allocator), or the order of the blocks.

A form may change what the C means. The search in tools/permute.py keeps a form only when the bytes agree.
"""
import copy
import itertools
import re

from pycparser import c_ast, c_generator, c_parser

GENERATOR = c_generator.CGenerator()
TYPES = [["char"], ["unsigned", "char"], ["short"], ["unsigned", "short"], ["int"], ["unsigned", "int"]]
COMMUTATIVE = {"+", "*", "&", "|", "^", "==", "!="}
MIRROR = {"<": ">", ">": "<", "<=": ">=", ">=": "<="}
NEGATE = {"<": ">=", ">=": "<", ">": "<=", "<=": ">", "==": "!=", "!=": "=="}
EDGE = {"<": ("<=", -1), ">": (">=", 1), "<=": ("<", 1), ">=": (">", -1)}
ARITHMETIC = {"+", "-", "*", "/", "%", "&", "|", "^", "<<", ">>"}


def show(node):
    return GENERATOR.visit(node)


def walk(node):
    """(node, parent, slot) of every node below NODE; slot is an attribute name or (list name, index)."""
    for name, child in node.children():
        found = re.fullmatch(r"(\w+)\[(\d+)\]", name)
        yield child, node, (found[1], int(found[2])) if found else name
        yield from walk(child)


def get(parent, slot):
    return getattr(parent, slot[0])[slot[1]] if isinstance(slot, tuple) else getattr(parent, slot)


def put(parent, slot, value):
    if isinstance(slot, tuple):
        getattr(parent, slot[0])[slot[1]] = value
    else:
        setattr(parent, slot, value)


def number(value):
    return c_ast.Constant("int", str(value)) if value >= 0 else c_ast.UnaryOp("-", c_ast.Constant("int", str(-value)))


def is_int(node):
    return isinstance(node, c_ast.Constant) and node.type == "int"


def block(node):
    """The statements of an arm or a loop body."""
    if node is None:
        return []
    return list(node.block_items or []) if isinstance(node, c_ast.Compound) else [node]


def negated(cond):
    if isinstance(cond, c_ast.BinaryOp) and cond.op in NEGATE:
        return c_ast.BinaryOp(NEGATE[cond.op], cond.left, cond.right)
    if isinstance(cond, c_ast.BinaryOp) and cond.op in ("&&", "||"):
        return c_ast.BinaryOp("||" if cond.op == "&&" else "&&", negated(cond.left), negated(cond.right))
    if isinstance(cond, c_ast.UnaryOp) and cond.op == "!":
        return cond.expr
    return c_ast.UnaryOp("!", cond)


def leaves(statement):
    return isinstance(statement, (c_ast.Return, c_ast.Break, c_ast.Continue, c_ast.Goto))


def declaration(name, names, pointer=0):
    kind = c_ast.TypeDecl(name, [], None, c_ast.IdentifierType(list(names)))
    for _ in range(pointer):
        kind = c_ast.PtrDecl([], kind)
    return c_ast.Decl(name, [], [], [], [], kind, None, None)


class Pretty(c_generator.CGenerator):
    """The project's layout: four spaces, an opening brace on its line, no braces around one short statement."""

    def __init__(self):
        super().__init__(reduce_parentheses=True)

    def _generate_stmt(self, n, add_indent=False):
        if isinstance(n, c_ast.Compound):
            return self.visit(n)
        indent = self._make_indent()
        text = self.visit(n)
        if isinstance(n, (c_ast.If, c_ast.For, c_ast.While, c_ast.DoWhile, c_ast.Switch, c_ast.Case, c_ast.Default,
                          c_ast.Label)):
            return indent + text.rstrip("\n") + "\n"
        return indent + text.rstrip(";") + ";\n"

    def visit_Cast(self, n):
        return f"({self._generate_type(n.to_type, emit_declname=False)}){self._parenthesize_unless_simple(n.expr)}"

    def visit_UnaryOp(self, n):
        text = super().visit_UnaryOp(n)
        return re.sub(r"^([*&!~-])\((\w+(?:\+\+|--))\)$", r"\1\2", text)

    def visit_TernaryOp(self, n):
        parts = [self.visit(x) if not isinstance(x, (c_ast.TernaryOp, c_ast.Assignment)) else f"({self.visit(x)})"
                 for x in (n.cond, n.iftrue, n.iffalse)]
        return f"{parts[0]} ? {parts[1]} : {parts[2]}"

    def arm(self, node, chained=False):
        """(opening, text, closing) of an arm or a loop body."""
        items = block(node)
        if chained and len(items) == 1 and isinstance(items[0], c_ast.If):
            return " ", self.visit(items[0]).lstrip(), ""
        self.indent_level += 4
        text = "".join(self._generate_stmt(i) for i in items) if items else self._make_indent() + ";\n"
        self.indent_level -= 4
        # A macro can hold several statements, so its call keeps the braces.
        macro = items and isinstance(items[0], c_ast.FuncCall) and show(items[0].name).isupper()
        plain = len(items) <= 1 and text.count("\n") <= 1 and not macro \
            and not (items and isinstance(items[0], c_ast.Decl))
        if plain:
            return "\n", text, ""
        return " {\n", text, self._make_indent() + "}"

    def visit_Compound(self, n):
        text = self._make_indent() + "{\n"
        self.indent_level += 4
        items = list(n.block_items or [])
        for i, item in enumerate(items):
            text += self._generate_stmt(item)
            if isinstance(item, c_ast.Decl) and i + 1 < len(items) and not isinstance(items[i + 1], c_ast.Decl):
                text += "\n"
        self.indent_level -= 4
        return text + self._make_indent() + "}\n"

    def visit_If(self, n):
        opening, text, closing = self.arm(n.iftrue)
        head = f"if ({self.visit(n.cond)})"
        if n.iffalse is None:
            return head + opening + text + closing
        more_open, more, more_close = self.arm(n.iffalse, chained=True)
        if (closing or more_close) and not (closing and more_close):    # both arms get braces, or none
            if not closing:
                opening, closing = " {\n", self._make_indent() + "}"
            elif more_open != " ":
                more_open, more_close = " {\n", self._make_indent() + "}"
        between = closing + " else" if closing else self._make_indent() + "else"
        return head + opening + text + between + more_open + more + more_close

    def visit_For(self, n):
        parts = [self.visit(x) if x is not None else "" for x in (n.init, n.cond, n.next)]
        head = "for (;;)" if not any(parts) else f"for ({parts[0]}; {parts[1]}; {parts[2]})".replace("; )", ";)")
        opening, text, closing = self.arm(n.stmt)
        return head + opening + text + closing

    def visit_While(self, n):
        opening, text, closing = self.arm(n.stmt)
        return f"while ({self.visit(n.cond)})" + opening + text + closing

    def visit_DoWhile(self, n):
        self.indent_level += 4
        text = "".join(self._generate_stmt(i) for i in block(n.stmt))
        self.indent_level -= 4
        return "do {\n" + text + self._make_indent() + f"}} while ({self.visit(n.cond)});"

    def visit_Switch(self, n):
        text = f"switch ({self.visit(n.cond)}) {{\n"
        text += "".join(self._generate_stmt(i) for i in block(n.stmt))
        return text + self._make_indent() + "}"

    def visit_Case(self, n):
        return f"case {self.visit(n.expr)}:\n" + self.case_body(n)

    def visit_Default(self, n):
        return "default:\n" + self.case_body(n)

    def case_body(self, n):
        self.indent_level += 4
        text = "".join(self._generate_stmt(i) for i in n.stmts or [])
        self.indent_level -= 4
        return text


def pretty(body, original=""):
    """BODY in the project's layout, with the comments of ORIGINAL in front of the lines that they stood before."""
    code = re.sub(r"/\*.*?\*/", " ", body, flags=re.DOTALL)
    text = "".join(f"typedef int {n};\n" for n in TYPEDEFS) + "void f(void)\n" + code
    tree = c_parser.CParser().parse(text).ext[-1].body
    out = []
    for line in Pretty().visit(tree).rstrip().split("\n"):
        line = line.rstrip()
        while len(line) > 120:
            bare = re.sub(r'"(?:\\.|[^"\\])*"', lambda m: "s" * len(m[0]), line)      # never break inside a text
            cut = max((bare.rfind(f"{mark} ", 60, 116) + len(mark) for mark in (",", "&&", "||", "+", "-", "*", "/", "?")
                       if bare.rfind(f"{mark} ", 60, 116) > 0), default=0)
            if not cut:
                break
            out.append(line[:cut])
            line = " " * (len(line) - len(line.lstrip()) + 4) + line[cut:].lstrip()
        out.append(line)

    def plain(text):
        return re.sub(r"[\s(){}]", "", re.sub(r"/\*.*?\*/", "", text, flags=re.DOTALL))

    at = 0
    for found in re.finditer(r"[ \t]*/\*.*?\*/", original, flags=re.DOTALL):
        line_start = original.rfind("\n", 0, found.start()) + 1
        beside = plain(original[line_start:found.start()])
        after = beside or next((plain(l) for l in re.sub(r"/\*.*?\*/", "", original[found.end():],
                                                        flags=re.DOTALL).split("\n") if plain(l)), "")
        places = [i for i in range(at, len(out)) if plain(out[i]) == after] if after else []
        if not places:
            print(f"comment without a place: {found[0].strip()[:100]}")
            continue
        at = places[0]
        if beside:
            out[at] += "  " + found[0].strip()
        else:
            indent = " " * (len(out[at]) - len(out[at].lstrip()))
            out[at:at] = [indent + ("" if i == 0 else " " if l.strip()[:1] == "*" else "   ") + l.strip()
                          for i, l in enumerate(found[0].strip().split("\n"))]
            at += found[0].strip().count("\n") + 1
    return "\n".join(out)


TYPEDEFS = []                                   # names that the caller found in the headers


class Body:
    """A function body as a tree, with every edit undone after its text was taken."""

    def __init__(self, body, signature, typedefs):
        plain = re.sub(r"/\*.*?\*/|//[^\n]*", " ", body, flags=re.DOTALL)
        text = "".join(f"typedef int {n};\n" for n in typedefs)
        self.parameters = {}
        head = re.sub(r"/\*.*?\*/", " ", signature, flags=re.DOTALL)
        try:
            function = c_parser.CParser().parse(text + head + "\n" + plain).ext[-1]
            arguments = function.decl.type.args
            for p in arguments.params if arguments else []:
                if getattr(p, "name", None) and not isinstance(p.type, (c_ast.FuncDecl, c_ast.ArrayDecl)):
                    self.parameters[p.name] = p
        except Exception:                       # noqa: BLE001  a signature with Watcom's own words
            function = c_parser.CParser().parse(text + "void permuted(void)\n" + plain).ext[-1]
        self.tree = function.body
        self.nodes = list(walk(self.tree))
        self.compounds = [self.tree] + [n for n, _, _ in self.nodes if isinstance(n, c_ast.Compound)]
        self.places = {}                        # id of a declaration -> its compound
        self.locals = {}
        for compound in self.compounds:
            for item in compound.block_items or []:
                if isinstance(item, c_ast.Decl):
                    self.places[id(item)] = compound
                    self.locals.setdefault(item.name, item)

    def text(self, *edits):
        """The body with EDITS, each (parent, slot, new value), and nothing changed afterwards."""
        before = []
        for parent, slot, value in edits:
            before.append((parent, slot, get(parent, slot)))
            put(parent, slot, value)
        out = show(self.tree)
        for parent, slot, value in reversed(before):
            put(parent, slot, value)
        return out

    def names_type(self, name):
        """The type of a local or parameter as text with ? for the name."""
        d = self.locals.get(name) or self.parameters.get(name)
        return re.sub(rf"\b{name}\b", "?", show(d.type)) if d is not None else None

    # -- order of evaluation ----------------------------------------------------------------------------

    def operands(self):
        for n, _, _ in self.nodes:
            if not isinstance(n, c_ast.BinaryOp):
                continue
            if n.op in COMMUTATIVE:
                yield "order", self.text((n, "left", n.right), (n, "right", n.left))
            if n.op in MIRROR:
                yield "order", self.text((n, "left", n.right), (n, "right", n.left), (n, "op", MIRROR[n.op]))
            if n.op in EDGE and is_int(n.right):
                op, step = EDGE[n.op]
                yield "compare", self.text((n, "op", op), (n, "right", number(int(n.right.value, 0) + step)))
            if n.op in ("&&", "||"):
                yield "order", self.text((n, "left", n.right), (n, "right", n.left))

    def sums(self):
        """Other groupings and orders of a + b - c."""
        def terms(node, sign=1):
            if isinstance(node, c_ast.BinaryOp) and node.op in "+-":
                return terms(node.left, sign) + terms(node.right, sign if node.op == "+" else -sign)
            return [(sign, node)]

        def fold(chosen):
            total = chosen[0][1]
            for sign, node in chosen[1:]:
                total = c_ast.BinaryOp("+" if sign > 0 else "-", total, node)
            return total

        for n, p, s in self.nodes:
            if not (isinstance(n, c_ast.BinaryOp) and n.op in "+-") or (isinstance(p, c_ast.BinaryOp) and p.op in "+-"):
                continue
            all_terms = terms(n)
            if not 3 <= len(all_terms) <= 7:
                continue
            count = len(all_terms)
            orders = [all_terms]
            if count <= 4:
                orders = [list(o) for o in itertools.permutations(all_terms)]
            else:
                for i in range(count):
                    for j in range(count):
                        if i != j:
                            moved = all_terms[:i] + all_terms[i + 1:]
                            moved.insert(j, all_terms[i])
                            orders.append(moved)
            for order in orders:
                if order[0][0] < 0:
                    continue
                yield "sum", self.text((p, s, fold(order)))
                for i in range(1, count - 1):
                    for j in range(i + 2, count + 1):
                        if order[i][0] > 0:
                            group = [*order[:i], (1, fold(order[i:j])), *order[j:]]
                            yield "sum", self.text((p, s, fold(group)))

    def assignments(self):
        for n, p, s in self.nodes:
            if isinstance(n, c_ast.Assignment):
                if n.op != "=":
                    left = copy.deepcopy(n.lvalue)
                    yield "assign", self.text((n, "rvalue", c_ast.BinaryOp(n.op[:-1], left, n.rvalue)), (n, "op", "="))
                    if n.op[:-1] in COMMUTATIVE:
                        yield "assign", self.text((n, "rvalue", c_ast.BinaryOp(n.op[:-1], n.rvalue, left)), (n, "op", "="))
                elif isinstance(n.rvalue, c_ast.BinaryOp) and n.rvalue.op in ARITHMETIC:
                    target, value = show(n.lvalue), n.rvalue
                    if show(value.left) == target:
                        yield "assign", self.text((n, "op", value.op + "="), (n, "rvalue", value.right))
                    elif show(value.right) == target and value.op in COMMUTATIVE:
                        yield "assign", self.text((n, "op", value.op + "="), (n, "rvalue", value.left))
            step = None
            if isinstance(p, (c_ast.Compound, c_ast.For, c_ast.If)) and s not in ("cond", "init"):
                if isinstance(n, c_ast.UnaryOp) and n.op in ("p++", "++", "p--", "--"):
                    step = n.expr, "+" if "+" in n.op else "-"
                elif isinstance(n, c_ast.Assignment) and n.op in ("+=", "-=") and show(n.rvalue) == "1":
                    step = n.lvalue, n.op[0]
                elif (isinstance(n, c_ast.Assignment) and n.op == "=" and isinstance(n.rvalue, c_ast.BinaryOp)
                      and n.rvalue.op in "+-" and show(n.rvalue.right) == "1" and show(n.rvalue.left) == show(n.lvalue)):
                    step = n.lvalue, n.rvalue.op
            if step:
                target, sign = step
                for new in (c_ast.UnaryOp(f"p{sign}{sign}", target), c_ast.UnaryOp(sign * 2, target),
                            c_ast.Assignment(f"{sign}=", target, number(1)),
                            c_ast.Assignment("=", target, c_ast.BinaryOp(sign, copy.deepcopy(target), number(1)))):
                    if show(new) != show(n):
                        yield "step", self.text((p, s, new))

    def steps_inside(self):
        """`*p = x; p++;` against `*p++ = x;`, and `x++; if (x > 9)` against `if (++x > 9)`."""
        for c in self.compounds:
            items = c.block_items or []
            for i in range(len(items) - 1):
                first, second = items[i], items[i + 1]
                if isinstance(second, c_ast.UnaryOp) and second.op in ("p++", "p--", "++", "--") \
                        and not isinstance(first, (c_ast.Decl, c_ast.For, c_ast.While, c_ast.DoWhile, c_ast.Compound)):
                    name = show(second.expr)
                    uses = [(n, p, s) for n, p, s in walk(first) if show(n) == name
                            and not (isinstance(p, c_ast.Assignment) and s == "lvalue")]
                    if len(uses) == 1:
                        n, p, s = uses[0]
                        yield "step", self.text((p, s, c_ast.UnaryOp("p" + second.op.lstrip("p"), n)),
                                                (c, "block_items", items[:i + 1] + items[i + 2:]))
                if isinstance(first, c_ast.UnaryOp) and first.op in ("p++", "p--", "++", "--") \
                        and isinstance(second, (c_ast.If, c_ast.Assignment)):
                    root = second.cond if isinstance(second, c_ast.If) else second.rvalue
                    holder, slot = (second, "cond") if isinstance(second, c_ast.If) else (second, "rvalue")
                    name = show(first.expr)
                    uses = [(n, p, s) for n, p, s in [(root, holder, slot), *walk(root)] if show(n) == name]
                    if uses:
                        n, p, s = uses[0]
                        new = c_ast.UnaryOp(first.op.lstrip("p"), n)
                        yield "step", self.text((p, s, new), (c, "block_items", items[:i] + items[i + 1:]))
            for i, item in enumerate(items):
                if isinstance(item, (c_ast.Assignment, c_ast.FuncCall, c_ast.If)):
                    root = item.cond if isinstance(item, c_ast.If) else item
                    pool = list(walk(root)) + ([(item.cond, item, "cond")] if isinstance(item, c_ast.If) else [])
                    for n, p, s in pool:
                        if isinstance(n, c_ast.UnaryOp) and n.op in ("p++", "p--", "++", "--"):
                            after = n.op.startswith("p")
                            if after and isinstance(item, c_ast.If):
                                continue
                            alone = c_ast.UnaryOp("p" + n.op.lstrip("p"), copy.deepcopy(n.expr))
                            new = items[:i] + ([item, alone] if after else [alone, item]) + items[i + 1:]
                            yield "step", self.text((p, s, n.expr), (c, "block_items", new))

    # -- which values exist -----------------------------------------------------------------------------

    def inlines(self):
        for c in self.compounds:
            items = c.block_items or []
            for at, item in enumerate(items):
                if not (isinstance(item, c_ast.Assignment) and item.op == "=" and isinstance(item.lvalue, c_ast.ID)
                        and item.lvalue.name in self.locals):
                    continue
                name, uses = item.lvalue.name, []
                for later in items[at + 1:]:
                    stop = isinstance(later, c_ast.Assignment) and show(later.lvalue) == name
                    uses += [(n, p, s) for n, p, s in walk(later) if isinstance(n, c_ast.ID) and n.name == name
                             and not (isinstance(p, c_ast.Assignment) and s == "lvalue")
                             and not (isinstance(p, c_ast.StructRef) and s == "field")]
                    if stop:
                        break
                if not uses or any(isinstance(p, c_ast.UnaryOp) and p.op in ("p++", "p--", "++", "--", "&")
                                   for _, p, _ in uses):
                    continue
                edits = [(p, s, item.rvalue) for _, p, s in uses]
                rest = items[:at] + items[at + 1:]
                count = sum(isinstance(n, c_ast.ID) and n.name == name for n, _, _ in self.nodes)
                if count == len(uses) + 1 and self.places[id(self.locals[name])] is c:
                    rest = [i for i in rest if not (isinstance(i, c_ast.Decl) and i.name == name)]
                    yield "inline", self.text(*edits, (c, "block_items", rest))
                elif count == len(uses) + 1:
                    home = self.places[id(self.locals[name])]
                    kept = [i for i in home.block_items if not (isinstance(i, c_ast.Decl) and i.name == name)]
                    yield "inline", self.text(*edits, (c, "block_items", rest), (home, "block_items", kept))
                else:
                    yield "inline", self.text(*edits, (c, "block_items", rest))
                if len(uses) > 1:
                    for edit in edits:
                        yield "inline", self.text(edit)
                if len(uses) == 1 and not isinstance(item.rvalue, c_ast.ID):
                    # the assignment inside the expression that uses it
                    n, p, s = uses[0]
                    yield "inline", self.text((p, s, item), (c, "block_items", rest))

    def value_type(self, node):
        """(type names, pointer depth) for a local that holds NODE, by the names that it uses."""
        first = node
        while isinstance(first, c_ast.BinaryOp):
            first = first.left
        if isinstance(first, c_ast.ID):
            d = self.locals.get(first.name) or self.parameters.get(first.name)
            if d is not None and isinstance(d.type, c_ast.PtrDecl) and isinstance(d.type.type, c_ast.TypeDecl) \
                    and isinstance(d.type.type.type, c_ast.IdentifierType):
                return d.type.type.type.names, 1
        return None

    def hoists(self, types):
        fresh = next(f"held{i}" for i in itertools.count() if f"held{i}" not in self.locals)
        count = sum(isinstance(i, c_ast.Decl) for i in self.tree.block_items)
        for c in self.compounds:
            items = c.block_items or []
            for at, item in enumerate(items):
                if isinstance(item, c_ast.If):
                    pool = [(item.cond, item, "cond"), *walk(item.cond)]
                elif isinstance(item, (c_ast.Assignment, c_ast.FuncCall, c_ast.Return)):
                    pool = list(walk(item))
                elif isinstance(item, c_ast.Switch):
                    pool = [(item.cond, item, "cond"), *walk(item.cond)]
                else:
                    continue
                seen = set()
                for n, p, s in pool:
                    good = isinstance(n, (c_ast.ArrayRef, c_ast.StructRef, c_ast.FuncCall, c_ast.Cast)) or \
                        (isinstance(n, c_ast.BinaryOp) and n.op in ARITHMETIC) or \
                        (isinstance(n, c_ast.UnaryOp) and n.op in ("*", "-", "~")) or \
                        (isinstance(n, c_ast.ID) and n.name.startswith("g_")
                         and not (isinstance(p, c_ast.StructRef) and s == "field")
                         and not (isinstance(p, c_ast.ArrayRef) and s == "name")
                         and not (isinstance(p, c_ast.StructRef) and s == "name"))
                    if not good or (isinstance(p, c_ast.Assignment) and s == "lvalue") \
                            or (isinstance(p, c_ast.UnaryOp) and p.op in ("&", "p++", "p--", "++", "--")) \
                            or (isinstance(p, c_ast.StructRef) and s == "name" and p.type == "."):
                        continue
                    same = show(n)
                    everywhere = [(q, t, c_ast.ID(fresh)) for later in items[at:] for m, q, t in
                                  ([(later.cond, later, "cond")] if isinstance(later, c_ast.If) else []) + list(walk(later))
                                  if type(m) is type(n) and show(m) == same
                                  and not (isinstance(q, c_ast.Assignment) and t == "lvalue")
                                  and not (isinstance(q, c_ast.UnaryOp) and q.op in ("&", "p++", "p--", "++", "--"))]
                    choices = [[(p, s, c_ast.ID(fresh))]]
                    if len(everywhere) > 1 and same not in seen:
                        choices.append(everywhere)
                    seen.add(same)
                    pointer = self.value_type(n) if isinstance(n, c_ast.BinaryOp) else None
                    for names, depth in [pointer] if pointer else [(t, 0) for t in types]:
                        d = declaration(fresh, names, depth)
                        for edits in choices:
                            assign = c_ast.Assignment("=", c_ast.ID(fresh), n)
                            body = items[:at] + [assign] + items[at:]
                            for place in (0, count) if count else (0,):
                                if c is self.tree:
                                    yield "hoist", self.text(*edits, (c, "block_items", body[:place] + [d] + body[place:]))
                                else:
                                    outer = self.tree.block_items
                                    yield "hoist", self.text(*edits, (c, "block_items", body),
                                                             (self.tree, "block_items", outer[:place] + [d] + outer[place:]))

    def variables(self):
        """One variable for two, two for one, and a parameter used as a local or copied into one."""
        def rename(old, new, nodes=None):
            return [(n, "name", new) for n, p, s in nodes or self.nodes if isinstance(n, c_ast.ID) and n.name == old
                    and not (isinstance(p, c_ast.StructRef) and s == "field")]

        def without(name, extra=()):
            """Edits that drop the declaration of NAME and the statements in EXTRA."""
            drop = {id(i) for i in extra} | {id(self.locals[name])}
            return [(c, "block_items", [i for i in c.block_items or [] if id(i) not in drop]) for c in self.compounds
                    if any(id(i) in drop for i in c.block_items or [])]

        scalars = {n: self.names_type(n) for n in self.locals}
        parameters = {n: self.names_type(n) for n in self.parameters}
        for gone, kept in itertools.permutations(scalars, 2):
            if scalars[gone] == scalars[kept] and self.locals[gone].init is None:
                yield "merge", self.text(*rename(gone, kept), *without(gone))
        for gone in scalars:
            for kept in parameters:
                if scalars[gone] == parameters[kept] and self.locals[gone].init is None:
                    copies = [n for n, p, _ in self.nodes if isinstance(p, c_ast.Compound)
                              and isinstance(n, c_ast.Assignment) and show(n) == f"{gone} = {kept}"]
                    yield "merge", self.text(*without(gone, copies), *rename(gone, kept))
        used, spans = self.uses(), self.loop_spans()
        place_of = {id(n): at for at, (n, _, _) in enumerate(self.nodes)}
        count = sum(isinstance(i, c_ast.Decl) for i in self.tree.block_items)
        for name, d in self.parameters.items():
            fresh = next(f"own{i}" for i in itertools.count() if f"own{i}" not in self.locals)
            new = copy.deepcopy(d)
            for m in [new, *(x for x, _, _ in walk(new))]:
                if isinstance(m, c_ast.TypeDecl) and m.declname == name:
                    m.declname = fresh
            new.name = fresh
            items = self.tree.block_items
            assign = c_ast.Assignment("=", c_ast.ID(fresh), c_ast.ID(name))
            for place in (0, count) if count else (0,):
                declared = items[:place] + [new] + items[place:]
                yield "copy", self.text(*rename(name, fresh),
                                        (self.tree, "block_items", declared[:count + 1] + [assign] + declared[count + 1:]))
        for name, d in self.locals.items():
            if d.init is not None or self.places[id(d)] is not self.tree:
                continue
            fresh = next(f"{name}{i}" for i in itertools.count(2) if f"{name}{i}" not in self.locals)
            new = copy.deepcopy(d)
            for m in [new, *(x for x, _, _ in walk(new))]:
                if isinstance(m, c_ast.TypeDecl) and m.declname == name:
                    m.declname = fresh
            new.name = fresh
            at = self.tree.block_items.index(d)
            for c in self.compounds:
                items = c.block_items or []
                for i, item in enumerate(items):
                    starts = isinstance(item, c_ast.Assignment) and item.op == "=" and show(item.lvalue) == name
                    loops = isinstance(item, c_ast.For) and item.init is not None and show(item.init).startswith(f"{name} = ")
                    if not (starts or loops):
                        continue
                    # The value that starts the new variable still reads the old one.
                    first = item.init.rvalue if loops else item.rvalue
                    old = {id(n) for n in [first, *(n for n, _, _ in walk(first))]}
                    after = [t for later in items[i:] for t in [(later, c, None), *walk(later)] if id(t[0]) not in old]
                    begin = place_of[id(item)]
                    end = begin + 1 + sum(1 for _ in walk(item))
                    if not all(self.starts(name, [u for u in used if b < u[0] < e]) for b, e, _ in spans
                               if b < begin and end <= e):
                        continue                # an outer loop brings the old value back
                    pools = [after]
                    if loops and self.starts(name, [u for u in used if u[0] >= end]):
                        pools.append([t for t in walk(item) if id(t[0]) not in old])
                    for pool in pools:
                        if len(rename(name, fresh, pool)) == len(rename(name, fresh)):
                            continue
                        for place in {at + 1, count}:
                            outer = self.tree.block_items
                            yield "split", self.text(*rename(name, fresh, pool),
                                                     (self.tree, "block_items", outer[:place] + [new] + outer[place:]))

    def uses(self):
        """(place in self.nodes, node, parent, slot) of every variable name."""
        return [(at, n, p, s) for at, (n, p, s) in enumerate(self.nodes) if isinstance(n, c_ast.ID)
                and not (isinstance(p, c_ast.StructRef) and s == "field")]

    @staticmethod
    def starts(name, places):
        """Whether the first use of NAME at these places sets it, or there is none."""
        for _, n, p, s in places:
            if n.name == name:
                return (isinstance(p, c_ast.Assignment) and p.op == "=" and s == "lvalue"
                        and not any(isinstance(m, c_ast.ID) and m.name == name for m in
                                    [p.rvalue, *(x for x, _, _ in walk(p.rvalue))]))
        return True

    def loop_spans(self):
        """(first place, place after the last, node) of every loop."""
        return [(at, at + 1 + sum(1 for _ in walk(n)), n) for at, (n, _, _) in enumerate(self.nodes)
                if isinstance(n, (c_ast.For, c_ast.While, c_ast.DoWhile))]

    def counters(self):
        """The counter of one loop becomes another local of its type, which must hold no value that is still needed."""
        used, starts, spans = self.uses(), self.starts, self.loop_spans()
        for begin, end, loop in spans:
            if not (isinstance(loop, c_ast.For) and isinstance(loop.init, c_ast.Assignment) and loop.init.op == "="
                    and isinstance(loop.init.lvalue, c_ast.ID) and loop.init.lvalue.name in self.locals):
                continue
            name = loop.init.lvalue.name
            inside = [u for u in used if begin < u[0] < end]
            outer = [[u for u in used if b < u[0] < e] for b, e, _ in spans if b < begin and end <= e]
            after = [u for u in used if u[0] >= end]
            if not (starts(name, inside) and all(starts(name, places) for places in (after, *outer))):
                continue
            for other in self.locals:
                if (other != name and self.names_type(other) == self.names_type(name)
                        and not any(n.name == other for _, n, _, _ in inside)
                        and all(starts(other, places) for places in (after, *outer))):
                    yield "counter", self.text(*[(n, "name", other) for _, n, _, _ in inside if n.name == name])

    # -- declarations -----------------------------------------------------------------------------------

    def declarations(self):
        for c in self.compounds:
            items = c.block_items or []
            places = [i for i, item in enumerate(items) if isinstance(item, c_ast.Decl)]
            for a, b in itertools.combinations(places, 2):
                new = list(items)
                new[a], new[b] = new[b], new[a]
                yield "declare", self.text((c, "block_items", new))
            for a in places:
                for b in places:
                    if abs(a - b) > 1:
                        new = items[:a] + items[a + 1:]
                        new.insert(b, items[a])
                        yield "declare", self.text((c, "block_items", new))
            for a in places:
                if items[a].init is None:
                    name = items[a].name
                    holding = [h for h in self.compounds if h is not c and any(
                        isinstance(n, c_ast.ID) and n.name == name for n, _, _ in walk(h))]
                    targets = holding if c is self.tree else [self.tree]
                    for t in targets:
                        if t is not c:
                            inner = [i for i in (t.block_items or [])]
                            last = sum(isinstance(i, c_ast.Decl) for i in inner)
                            for place in {0, last}:
                                yield "scope", self.text((c, "block_items", items[:a] + items[a + 1:]),
                                                         (t, "block_items", inner[:place] + [items[a]] + inner[place:]))
                elif not isinstance(items[a].init, c_ast.InitList):
                    rest = items[:a + 1] + items[a + 1:]
                    last = max(places) + 1
                    assign = c_ast.Assignment("=", c_ast.ID(items[a].name), items[a].init)
                    yield "declare", self.text((c, "block_items", rest[:last] + [assign] + rest[last:]),
                                               (items[a], "init", None))

    def types(self):
        for d in self.locals.values():
            if isinstance(d.type, c_ast.TypeDecl) and isinstance(d.type.type, c_ast.IdentifierType) \
                    and d.type.type.names in TYPES:
                for names in TYPES:
                    if names != d.type.type.names:
                        yield "type", self.text((d.type, "type", c_ast.IdentifierType(names)))

    def casts(self):
        for n, p, s in self.nodes:
            if isinstance(n, c_ast.Cast):
                yield "cast", self.text((p, s, n.expr))
            elif isinstance(n, (c_ast.ID, c_ast.ArrayRef, c_ast.StructRef, c_ast.BinaryOp)) \
                    and not (isinstance(p, c_ast.Assignment) and s == "lvalue") \
                    and not isinstance(p, (c_ast.UnaryOp, c_ast.Cast, c_ast.FuncCall, c_ast.StructRef)) \
                    and not (isinstance(p, c_ast.ArrayRef) and s == "name"):
                for names in TYPES:
                    base = c_ast.IdentifierType(names)
                    kind = c_ast.Typename(None, [], None, c_ast.TypeDecl(None, [], None, base))
                    yield "cast", self.text((p, s, c_ast.Cast(kind, n)))

    # -- blocks -----------------------------------------------------------------------------------------

    def branches(self):
        for n, p, s in self.nodes:
            if isinstance(n, c_ast.If):
                if n.iffalse is not None:
                    yield "arms", self.text((n, "cond", negated(n.cond)), (n, "iftrue", c_ast.Compound(block(n.iffalse))),
                                            (n, "iffalse", c_ast.Compound(block(n.iftrue))))
                if n.iffalse is None and isinstance(n.cond, c_ast.BinaryOp) and n.cond.op == "&&":
                    yield "arms", self.text((n, "cond", n.cond.left),
                                            (n, "iftrue", c_ast.Compound([c_ast.If(n.cond.right, n.iftrue, None)])))
                inner = block(n.iftrue)
                if n.iffalse is None and len(inner) == 1 and isinstance(inner[0], c_ast.If) and inner[0].iffalse is None:
                    yield "arms", self.text((n, "cond", c_ast.BinaryOp("&&", n.cond, inner[0].cond)),
                                            (n, "iftrue", inner[0].iftrue))
                if isinstance(n.cond, c_ast.BinaryOp) and n.cond.op == "||":
                    again = c_ast.If(n.cond.right, copy.deepcopy(n.iftrue), n.iffalse)
                    yield "arms", self.text((n, "cond", n.cond.left), (n, "iffalse", again))
                a, b = block(n.iftrue), block(n.iffalse)
                if len(a) == len(b) == 1 and isinstance(a[0], c_ast.Assignment) and isinstance(b[0], c_ast.Assignment) \
                        and a[0].op == b[0].op and show(a[0].lvalue) == show(b[0].lvalue):
                    yield "ternary", self.text((p, s, c_ast.Assignment(a[0].op, a[0].lvalue, c_ast.TernaryOp(
                        n.cond, a[0].rvalue, b[0].rvalue))))
                if len(a) == len(b) == 1 and isinstance(a[0], c_ast.Return) and isinstance(b[0], c_ast.Return) \
                        and a[0].expr is not None and b[0].expr is not None:
                    yield "ternary", self.text((p, s, c_ast.Return(c_ast.TernaryOp(n.cond, a[0].expr, b[0].expr))))
            if isinstance(n, (c_ast.Assignment, c_ast.Return, c_ast.FuncCall)) and isinstance(p, (c_ast.Compound, c_ast.If)) \
                    and s != "cond":
                for m, q, t in walk(n):
                    if isinstance(m, c_ast.TernaryOp):
                        whole = show(n)
                        put(q, t, m.iftrue)
                        first = copy.deepcopy(n)
                        put(q, t, m.iffalse)
                        second = copy.deepcopy(n)
                        put(q, t, m)
                        assert show(n) == whole
                        yield "ternary", self.text((p, s, c_ast.If(m.cond, c_ast.Compound([first]),
                                                                   c_ast.Compound([second]))))
                        yield "ternary", self.text((m, "cond", negated(m.cond)), (m, "iftrue", m.iffalse),
                                                   (m, "iffalse", m.iftrue))
            if isinstance(n, (c_ast.If, c_ast.While, c_ast.TernaryOp, c_ast.DoWhile)):
                cond = n.cond
                if isinstance(cond, c_ast.BinaryOp) and cond.op == "!=" and show(cond.right) == "0":
                    yield "truth", self.text((n, "cond", cond.left))
                elif isinstance(cond, c_ast.BinaryOp) and cond.op == "==" and show(cond.right) == "0":
                    yield "truth", self.text((n, "cond", c_ast.UnaryOp("!", cond.left)))

    def exits(self):
        void = not any(isinstance(n, c_ast.Return) and n.expr is not None for n, _, _ in self.nodes)
        for c in self.compounds:
            items = c.block_items or []
            for i, item in enumerate(items):
                if isinstance(item, c_ast.If):
                    a, b, rest = block(item.iftrue), block(item.iffalse), items[i + 1:]
                    if not b and a and leaves(a[-1]) and rest:
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(negated(item.cond), c_ast.Compound(rest), None), *a]))
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(item.cond, item.iftrue, c_ast.Compound(rest))]))
                    if b and a and leaves(a[-1]):
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(item.cond, item.iftrue, None), *b, *rest]))
                    if not b and len(rest) == 1 and isinstance(rest[0], c_ast.Return):
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(negated(item.cond), c_ast.Compound([copy.deepcopy(rest[0])]), None), *a]
                            + ([] if a and leaves(a[-1]) else rest)))
                    if void and c is self.tree and not b and not rest:
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(negated(item.cond), c_ast.Compound([c_ast.Return(None)]), None), *a]))
                    if b and rest and not isinstance(rest[0], c_ast.Label):
                        for many in {1, len(rest)}:
                            if many > 6:
                                continue
                            first = c_ast.Compound(a if a and leaves(a[-1]) else a + rest[:many])
                            second = c_ast.Compound(b if b and leaves(b[-1]) else b + rest[:many])
                            yield "tail", self.text((c, "block_items", items[:i] + [
                                c_ast.If(item.cond, first, second), *rest[many:]]))
                    if a and b and show(a[-1]) == show(b[-1]):
                        yield "tail", self.text((c, "block_items", items[:i] + [
                            c_ast.If(item.cond, c_ast.Compound(a[:-1]), c_ast.Compound(b[:-1])), a[-1], *rest]))
                    if not b and a and leaves(a[-1]) and rest and isinstance(rest[0], c_ast.If) and \
                            [show(x) for x in block(rest[0].iftrue)] == [show(x) for x in a]:
                        joined = c_ast.If(c_ast.BinaryOp("||", item.cond, rest[0].cond), item.iftrue, rest[0].iffalse)
                        yield "exit", self.text((c, "block_items", items[:i] + [joined] + rest[1:]))
                    if not b and a and leaves(a[-1]) and isinstance(item.cond, c_ast.BinaryOp) and item.cond.op == "||":
                        yield "exit", self.text((c, "block_items", items[:i] + [
                            c_ast.If(item.cond.left, item.iftrue, None),
                            c_ast.If(item.cond.right, copy.deepcopy(item.iftrue), None), *rest]))

    def zeros(self):
        """`return p;` where p is known to be zero against `return 0;`, and the other way round."""
        names = [n for n in [*self.locals, *self.parameters]]
        for n, _, _ in self.nodes:
            if isinstance(n, c_ast.Return) and n.expr is not None:
                if isinstance(n.expr, c_ast.ID) and n.expr.name in names:
                    yield "exit", self.text((n, "expr", number(0)))
                elif show(n.expr) in ("0", "NULL"):
                    for name in names:
                        yield "exit", self.text((n, "expr", c_ast.ID(name)))
        for c in self.compounds:
            items = c.block_items or []
            for i in range(len(items) - 1):     # x = e; return x; against return e; is an inline
                if isinstance(items[i], c_ast.Assignment) and items[i].op == "=" and isinstance(items[i + 1], c_ast.Return) \
                        and items[i + 1].expr is not None:
                    a, r = items[i], items[i + 1].expr
                    if show(r) == show(a.lvalue) and not isinstance(a.lvalue, c_ast.ID):
                        yield "chain", self.text((items[i + 1], "expr", copy.deepcopy(a.rvalue)))
                        yield "chain", self.text((items[i + 1], "expr", a), (c, "block_items", items[:i] + items[i + 1:]))
                    elif show(r) == show(a.rvalue):
                        yield "chain", self.text((items[i + 1], "expr", copy.deepcopy(a.lvalue)))
                        yield "chain", self.text((items[i + 1], "expr", a), (c, "block_items", items[:i] + items[i + 1:]))

    def loops(self):
        for c in self.compounds:
            items = c.block_items or []
            for i, item in enumerate(items):
                if isinstance(item, c_ast.For) and not isinstance(item.init, c_ast.DeclList):
                    body = block(item.stmt)
                    skips = any(isinstance(n, c_ast.Continue) for b in body for n, _, _ in [(b, None, None), *walk(b)])
                    init = [item.init] if item.init is not None else []
                    after = [item.next] if item.next is not None else []
                    if item.cond is not None and not skips:
                        yield "loop", self.text((c, "block_items", items[:i] + init + [
                            c_ast.While(item.cond, c_ast.Compound(body + after))] + items[i + 1:]))
                        yield "loop", self.text((c, "block_items", items[:i] + init + [
                            c_ast.DoWhile(item.cond, c_ast.Compound(body + after))] + items[i + 1:]))
                        yield "loop", self.text((c, "block_items", items[:i] + init + [c_ast.If(
                            item.cond, c_ast.Compound([c_ast.DoWhile(copy.deepcopy(item.cond), c_ast.Compound(body + after))]),
                            None)] + items[i + 1:]))
                    if item.cond is None and body and isinstance(body[0], c_ast.If) and body[0].iffalse is None \
                            and len(block(body[0].iftrue)) == 1 and isinstance(block(body[0].iftrue)[0], c_ast.Break):
                        yield "loop", self.text((item, "cond", negated(body[0].cond)), (item, "stmt", c_ast.Compound(body[1:])))
                    if item.init is None and i and isinstance(items[i - 1], c_ast.Assignment):
                        yield "loop", self.text((item, "init", items[i - 1]), (c, "block_items", items[:i - 1] + items[i:]))
                if isinstance(item, c_ast.While):
                    body = block(item.stmt)
                    leave = c_ast.If(negated(item.cond), c_ast.Compound([c_ast.Break()]), None)
                    yield "loop", self.text((c, "block_items", items[:i] + [
                        c_ast.For(None, None, None, c_ast.Compound([leave, *body]))] + items[i + 1:]))
                    yield "loop", self.text((c, "block_items", items[:i] + [
                        c_ast.DoWhile(item.cond, item.stmt)] + items[i + 1:]))
                    if i and body and isinstance(items[i - 1], c_ast.Assignment) \
                            and isinstance(body[-1], (c_ast.UnaryOp, c_ast.Assignment)):
                        yield "loop", self.text((c, "block_items", items[:i - 1] + [
                            c_ast.For(items[i - 1], item.cond, body[-1], c_ast.Compound(body[:-1]))] + items[i + 1:]))
                if isinstance(item, c_ast.DoWhile):
                    yield "loop", self.text((c, "block_items", items[:i] + [
                        c_ast.While(item.cond, item.stmt)] + items[i + 1:]))

    def statements(self):
        for c in self.compounds:
            items = c.block_items or []
            first = sum(isinstance(i, c_ast.Decl) for i in items)
            for a in range(first, len(items)):
                for b in range(a + 1, min(a + 5, len(items))):
                    if isinstance(items[a], c_ast.Return) or isinstance(items[b], c_ast.Return):
                        continue
                    down = items[:a] + items[a + 1:b + 1] + [items[a]] + items[b + 1:]
                    yield "statements", self.text((c, "block_items", down))
                    if b - a > 1:
                        up = items[:a] + [items[b]] + items[a:b] + items[b + 1:]
                        yield "statements", self.text((c, "block_items", up))
            for i, item in enumerate(items):
                if isinstance(item, c_ast.Assignment) and item.op == "=":
                    if isinstance(item.rvalue, c_ast.Assignment) and item.rvalue.op == "=":
                        inner = item.rvalue
                        for one, two in ((inner, c_ast.Assignment("=", item.lvalue, copy.deepcopy(inner.rvalue))),
                                         (c_ast.Assignment("=", item.lvalue, inner.rvalue),
                                          c_ast.Assignment("=", inner.lvalue, copy.deepcopy(inner.rvalue))),
                                         (inner, c_ast.Assignment("=", item.lvalue, copy.deepcopy(inner.lvalue)))):
                            yield "chain", self.text((c, "block_items", items[:i] + [one, two] + items[i + 1:]))
                        yield "chain", self.text((item, "lvalue", inner.lvalue), (inner, "lvalue", item.lvalue))
                    later = items[i + 1] if i + 1 < len(items) else None
                    if isinstance(later, c_ast.Assignment) and later.op == "=" \
                            and show(later.rvalue) in (show(item.rvalue), show(item.lvalue)):
                        for outer, inner in ((later, item), (item, later)):
                            yield "chain", self.text((c, "block_items", items[:i] + [c_ast.Assignment(
                                "=", outer.lvalue, c_ast.Assignment("=", inner.lvalue, item.rvalue))] + items[i + 2:]))
                    if show(item.lvalue) != show(item.rvalue) and isinstance(later, c_ast.Assignment) and later.op == "=" \
                            and show(later.rvalue) == show(item.rvalue) and isinstance(item.rvalue, c_ast.Constant):
                        yield "chain", self.text((later, "rvalue", copy.deepcopy(item.lvalue)))
                    value = item.rvalue
                    if isinstance(item.lvalue, c_ast.ID) and isinstance(value, c_ast.BinaryOp) and value.op in ARITHMETIC:
                        yield "apart", self.text((c, "block_items", items[:i] + [
                            c_ast.Assignment("=", item.lvalue, value.left),
                            c_ast.Assignment(value.op + "=", copy.deepcopy(item.lvalue), value.right)] + items[i + 1:]))
                    if isinstance(item.lvalue, c_ast.ID) and isinstance(later, c_ast.Assignment) and later.op != "=" \
                            and show(later.lvalue) == show(item.lvalue):
                        yield "apart", self.text((item, "rvalue", c_ast.BinaryOp(later.op[:-1], value, later.rvalue)),
                                                 (c, "block_items", items[:i + 1] + items[i + 2:]))


def plainer(body, signature, typedefs):
    """Starting points with fewer inventions: BODY without casts, without locals that only hold a value for its next
    use, and without locals that copy a parameter. Each can be nearer to the original than BODY."""
    def fold(text, rules, good):
        for _ in range(60):
            b = Body(text, signature, typedefs)
            source = {"inline": b.inlines, "merge": b.variables, "cast": b.casts}
            size = len(b.locals), len(text)
            better = None
            for rule in rules:
                for found, new in source[rule]():
                    if found == rule and good(rule, size, new):
                        better = new
                        break
                if better:
                    break
            if better is None:
                return text
            text = better
        return text

    def fewer(rule, size, new):
        if rule == "cast":
            return len(new) < size[1]
        after = Body(new, signature, typedefs)
        return len(after.locals) < size[0] and not (rule == "merge" and len(after.nodes) >= size[1])

    out = []
    for rules in (("cast",), ("inline",), ("inline", "cast"), ("merge",), ("merge", "inline", "cast")):
        try:
            text = show(Body(fold(show(Body(body, signature, typedefs).tree), rules, fewer), signature, typedefs).tree)
        except (AttributeError, KeyError, RecursionError):
            continue
        if text not in out:
            out.append(text)
    return out


def orders(body, signature, typedefs, limit, rng):
    """BODY with its function-level declarations in every order, or in LIMIT random ones when there are more."""
    b = Body(body, signature, typedefs)
    items = b.tree.block_items or []
    places = [i for i, item in enumerate(items) if isinstance(item, c_ast.Decl) and item.init is None]
    total = 1
    for n in range(2, len(places) + 1):
        total *= n
    chosen = itertools.permutations(places) if total <= limit else \
        (rng.sample(places, len(places)) for _ in range(limit))
    seen = set()
    for order in chosen:
        new = list(items)
        for at, source in zip(places, order):
            new[at] = items[source]
        text = b.text((b.tree, "block_items", new))
        if text not in seen:
            seen.add(text)
            yield text


def neighbours(body, signature, typedefs, wide=True, first=()):
    """(rule, text) of every form one step away. WIDE adds casts and locals of other widths, which are many. The rules
    named in FIRST come before the others."""
    b = Body(body, signature, typedefs)
    parts = [({"exit", "tail"}, b.exits()), ({"exit", "chain"}, b.zeros()), ({"arms", "ternary", "truth"}, b.branches()),
             ({"loop"}, b.loops()), ({"counter"}, b.counters()), ({"inline"}, b.inlines()),
             ({"merge", "copy", "split"}, b.variables()),
             ({"statements", "chain", "apart"}, b.statements()), ({"step"}, b.steps_inside()),
             ({"assign", "step"}, b.assignments()), ({"order", "compare"}, b.operands()),
             ({"declare", "scope"}, b.declarations()), ({"sum"}, b.sums()), ({"type"}, b.types()),
             ({"hoist"}, b.hoists([["int"], ["char"], ["short"]] if wide else [["int"]]))]
    if wide:
        parts.append(({"cast"}, b.casts()))
    place = {rule: i for i, rule in enumerate(first)}
    parts.sort(key=lambda part: min((place[r] for r in part[0] if r in place), default=len(place)))
    seen = {show(b.tree)}
    for _, part in parts:
        for rule, text in part:
            if text not in seen:
                seen.add(text)
                yield rule, text
