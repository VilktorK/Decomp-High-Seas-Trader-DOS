"""Find the objects of the Watcom libraries in the original code.

    tools/box python3 tools/mapping/match_libs.py            # every tree; writes the files below for the best one

An object fits where every byte outside its fixups equals the original, and where each fixup names a target that
agrees with all other fixups of the same name. Then the object shipped in that form in 1995. build/map/library.csv lists the
placed objects for map_exe.py, and data/map/runtime.csv the address of each name of the runtime for tools/match.py.
"""
import csv
import re
import struct

import omf
from image import CODE, ROOT, Image

LIBRARIES = ["DOS/CLIB3R.LIB", "MATH3R.LIB", "MATH387R.LIB", "DOS/EMU387.LIB"]
TREES = ["watcom95", "watcom95a", "watcom95b", "watcom95c"]
FIELDS = "address size library module symbol".split()
SURE = 12                       # an object with fewer fixed bytes is placed only where a reference points
# Runtime routines of two or five bytes, too short to place: the code shows what each one is.
SHORT = {0x71530: "delay_",     # jmp __delay_
         0x72791: "_disable_",  # cli, ret
         0x72793: "_enable_"}   # sti, ret


class Piece:
    """One code segment of one library module."""

    def __init__(self, library, module, index):
        self.library, self.module, self.index = library, module, index
        segment = module.segments[index]
        self.segment, self.size = segment, segment.size
        self.mask = bytearray(segment.present)
        for f in segment.fixups:
            self.mask[f.offset:f.offset + f.width] = bytes(f.width)
        self.fixed = sum(self.mask)
        self.pattern = re.compile(b"".join(re.escape(segment.data[i:i + 1]) if self.mask[i] else b"."
                                           for i in range(self.size)), re.DOTALL)
        # Watcom links without regard to case, and some objects spell a name in mixed case.
        self.publics = [(p.name.lower(), p.offset) for p in module.publics if p.segment == index]
        self.address = None

    def places(self, code):
        at = 0
        while (match := self.pattern.search(code, at)) is not None:
            yield CODE + match.start()
            at = match.start() + 1

    def references(self, image, address):
        """(name, address) of everything that this segment's fixups name, as the original at ADDRESS shows it."""
        for f in self.segment.fixups:
            if f.kind not in ("off32", "rel32"):
                continue
            site = address + f.offset
            raw = struct.unpack("<I", image.read(site, 4))[0]
            if f.self_relative:
                if site in image.fixups:
                    return
                value = (site + 4 + raw) & 0xFFFFFFFF
            else:
                if site not in image.fixups:
                    yield None, None
                    continue
                value = raw
            name = f.target.lower() if f.target_kind == "ext" else f"{self.module.name}:{f.target}"
            if f.target_kind == "grp":
                continue
            yield name, (value - f.displacement) & 0xFFFFFFFF


def pieces_of(tree):
    out = []
    for library in LIBRARIES:
        for module in omf.load(ROOT / "toolchain" / tree / "LIB386" / library):
            for index, segment in enumerate(module.segments):
                if segment.class_name == "CODE" and segment.size:
                    out.append(Piece(library, module, index))
    return out


def place(image, tree):
    code = bytes(image.objects[0].data)
    pieces = pieces_of(tree)
    candidates = {p: list(p.places(code)) if p.fixed >= SURE else [] for p in pieces}
    symbols, taken = {}, {}                             # name -> address, address -> Piece

    def fits(piece, address):
        if any(a < address + piece.size and address < a + p.size for a, p in taken.items()):
            return None
        known = {name: address + offset for name, offset in piece.publics}
        for name, value in piece.references(image, address):
            if name is None or known.setdefault(name, value) != value:
                return None
        for offset_name, offset in piece.publics:
            known[offset_name] = address + offset
        return known if all(symbols.get(n, v) == v for n, v in known.items()) else None

    def take(piece, address, known):
        piece.address = address
        taken[address] = piece
        symbols.update(known)

    changed = True
    while changed:
        changed = False
        # 1. Objects with one possible place.
        for piece, places in candidates.items():
            if piece.address is not None:
                continue
            good = [(a, k) for a in places if (k := fits(piece, a)) is not None]
            if len(good) == 1:
                take(piece, *good[0])
                changed = True
        # 2. Objects that a reference of a placed object points at.
        for piece in pieces:
            if piece.address is not None:
                continue
            for name, offset in piece.publics:
                if name in symbols:
                    address = symbols[name] - offset
                    if CODE <= address < CODE + len(code) and piece.pattern.match(code, address - CODE):
                        known = fits(piece, address)
                        if known is not None:
                            take(piece, address, known)
                            changed = True
                            break
        # 3. The linker packs objects, so a small one that no reference reaches sits right behind a placed one.
        if not changed:
            for address in sorted(a + p.size for a, p in taken.items()):
                if address in taken or address >= CODE + len(code):
                    continue
                good = [(p, k) for p in pieces if p.address is None and p.fixed >= 4
                        and p.pattern.match(code, address - CODE) and (k := fits(p, address)) is not None]
                if len({p.pattern.pattern for p, _ in good}) == 1:
                    take(good[0][0], address, good[0][1])
                    changed = True
    return [p for p in pieces if p.address is not None], symbols, pieces, candidates


def main():
    image = Image()
    results = {}
    for tree in TREES:
        placed, symbols, _, _ = place(image, tree)
        results[tree] = (placed, symbols)
        size = sum(p.size for p in placed)
        missing = []
        for name, address in sorted(symbols.items(), key=lambda s: s[1]):
            if ":" not in name and CODE <= address < CODE + len(image.objects[0].data):
                if not any(p.address <= address < p.address + p.size for p in placed):
                    missing.append(f"{name}@{address:05X}")
        print(f"{tree}: {len(placed)} objects placed, {size} bytes; {len(missing)} referenced code symbols "
              f"have no object: {' '.join(missing[:12])}")
    best = max(TREES, key=lambda t: sum(p.size for p in results[t][0]))
    placed, symbols = results[best]
    path = ROOT / "build/map/library.csv"
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", newline="") as file:
        writer = csv.writer(file, lineterminator="\n")
        writer.writerow(FIELDS)
        for p in sorted(placed, key=lambda p: p.address):
            names = " ".join(n for n, _ in sorted(p.publics, key=lambda x: x[1]))
            writer.writerow([f"0x{p.address:05X}", p.size, p.library, p.module.name, names])
    with (ROOT / "data/map/runtime.csv").open("w", newline="") as file:
        writer = csv.writer(file, lineterminator="\n")
        writer.writerow(["address", "name"])
        symbols.update({name: address for address, name in SHORT.items()})
        writer.writerows([f"0x{a:05X}", n] for n, a in sorted(symbols.items(), key=lambda s: (s[1], s[0])))
    print(f"best: {best}")
    for tree in TREES:
        other = {(p.address, p.size) for p in results[tree][0]}
        mine = {(p.address, p.size) for p in placed}
        print(f"  {tree}: {len(mine - other)} places of {best} missing, {len(other - mine)} extra")


if __name__ == "__main__":
    main()
