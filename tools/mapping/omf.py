"""OMF objects and libraries, as Watcom writes them.

`load(path)` returns the modules of an object file or library. `write(module)` returns the bytes of one object.
"""
import itertools
import struct
from dataclasses import dataclass, field

# Kind of the patched location: name and width.
LOCATIONS = {0: ("byte", 1), 1: ("off16", 2), 2: ("sel16", 2), 3: ("ptr1616", 4), 4: ("hibyte", 1),
             5: ("off16", 2), 9: ("off32", 4), 11: ("ptr1632", 6), 13: ("off32", 4)}
ALIGNS = {0: 0, 1: 1, 2: 2, 3: 16, 4: 256, 5: 4}


@dataclass
class Fixup:
    offset: int                 # of the patched location in its segment
    kind: str                   # a name of LOCATIONS
    width: int
    self_relative: bool
    target_kind: str            # "seg", "grp" or "ext"
    target: str                 # name of the segment, group or external symbol
    target_index: int           # its index in the module's list
    displacement: int           # added to the target; the data holds zero at an "off32" or "off16" location
    record: int = 0             # number of the FIXUPP record that held it


@dataclass
class Segment:
    name: str
    class_name: str
    size: int
    align: int
    data: bytearray = field(default_factory=bytearray)
    present: bytearray = field(default_factory=bytearray)       # 1 where a data record wrote the byte
    fixups: list = field(default_factory=list)


@dataclass
class Public:
    name: str
    segment: int                # index into Module.segments, -1 for an absolute symbol
    offset: int
    local: bool = False


@dataclass
class Module:
    name: str
    segments: list = field(default_factory=list)
    groups: list = field(default_factory=list)          # (name, [segment indexes])
    externals: list = field(default_factory=list)
    publics: list = field(default_factory=list)
    communals: dict = field(default_factory=dict)       # name -> size
    comments: list = field(default_factory=list)        # (class, bytes)
    start: tuple = None                                 # (segment index, offset) of the program's entry, for write
    keep_order: bool = False                            # write each fixup on its own, in the order of the list


class Reader:
    def __init__(self, data):
        self.data, self.at = data, 0

    def more(self):
        return self.at < len(self.data)

    def byte(self):
        self.at += 1
        return self.data[self.at - 1]

    def take(self, n):
        self.at += n
        return self.data[self.at - n:self.at]

    def number(self, n):
        return int.from_bytes(self.take(n), "little")

    def index(self):
        first = self.byte()
        return ((first & 0x7F) << 8) | self.byte() if first & 0x80 else first

    def name(self):
        return self.take(self.byte()).decode("cp437")

    def comlength(self):
        first = self.byte()
        if first == 0x81:
            return self.number(2)
        if first == 0x84:
            return self.number(3)
        if first == 0x88:
            return self.number(4)
        return first


def _records(data, at):
    while at + 3 <= len(data):
        kind, length = data[at], struct.unpack_from("<H", data, at + 1)[0]
        yield kind, data[at + 3:at + 3 + length - 1], at + 3 + length
        at += 3 + length


def _iterated(r, wide):
    repeat, blocks = r.number(4 if wide else 2), r.number(2)
    if blocks == 0:
        content = bytes(r.take(r.byte()))
    else:
        content = b"".join(_iterated(r, wide) for _ in range(blocks))
    return content * repeat


def _module(data, at):
    """One module that starts at AT, and the offset behind its MODEND record."""
    module, names, last, threads = Module(""), [""], None, {}
    records = 0                 # FIXUPP records so far
    easy = False                # "Easy OMF-386": all offsets and lengths are 32-bit, whatever the record type says
    for kind, body, end in _records(data, at):
        r, wide = Reader(body), 1 if easy else kind & 1
        base = kind & 0xFE
        if base == 0x80 or kind == 0x82:
            module.name = r.name()
        elif kind == 0x88:
            r.byte()
            module.comments.append((r.byte(), bytes(body[2:])))
            easy = easy or module.comments[-1] == (0xAA, b"80386")
        elif kind in (0x96, 0xCA):
            while r.more():
                names.append(r.name())
        elif base == 0x98:
            attributes = r.byte()
            align = attributes >> 5
            if align == 0:
                r.take(3)
            size = r.number(4 if wide else 2)
            if attributes & 2:
                size = 1 << 32 if wide else 0x10000
            name, class_name = names[r.index()], names[r.index()]
            r.index()
            module.segments.append(Segment(name, class_name, size, ALIGNS.get(align, 1), bytearray(size),
                                           bytearray(size)))
        elif base == 0x9A:
            name, members = names[r.index()], []
            while r.more():
                r.byte()
                members.append(r.index() - 1)
            module.groups.append((name, members))
        elif kind in (0x8C, 0xB4, 0xB5):
            while r.more():
                module.externals.append(r.name())
                r.index()
        elif kind == 0xBC:
            while r.more():
                module.externals.append(names[r.index()])
                r.index()
        elif kind in (0xB0, 0xB8):
            while r.more():
                name = r.name()
                r.index()
                if r.byte() == 0x61:
                    size = r.comlength() * r.comlength()
                else:
                    size = r.comlength()
                module.externals.append(name)
                module.communals[name] = size
        elif base in (0x90, 0xB6):
            r.index()
            segment = r.index()
            if segment == 0:
                r.take(2)
            while r.more():
                name = r.name()
                offset = r.number(4 if wide else 2)
                r.index()
                module.publics.append(Public(name, segment - 1, offset, base == 0xB6))
        elif base in (0xA0, 0xA2):
            segment = module.segments[r.index() - 1]
            offset = r.number(4 if wide else 2)
            if base == 0xA0:
                content = bytes(body[r.at:])
            else:
                content = b""
                while r.more():
                    content += _iterated(r, wide and not easy)     # Easy OMF keeps 16-bit repeat counts
            segment.data[offset:offset + len(content)] = content
            segment.present[offset:offset + len(content)] = b"\1" * len(content)
            last = (segment, offset)
        elif base == 0x9C:
            records += 1
            before = len(last[0].fixups)
            _fixups(module, r, wide, easy, last, threads)
            for f in last[0].fixups[before:]:
                f.record = records
        elif base == 0x8A:
            return module, end
        elif kind in (0xC2, 0xC3):
            raise SystemExit(f"{module.name}: COMDAT records are not supported")
    raise SystemExit(f"{module.name}: no MODEND record")


def _fixups(module, r, wide, easy, last, threads):
    segment, base = last
    while r.more():
        first = r.byte()
        if not first & 0x80:                            # THREAD subrecord
            is_frame, method, number = first & 0x40, (first >> 2) & 7, first & 3
            index = r.index() if method < 3 or not is_frame else 0
            threads[(bool(is_frame), number)] = (method, index)
            continue
        locat = (first << 8) | r.byte()
        self_relative = not locat & 0x4000
        location = (locat >> 10) & 0xF
        if easy:
            location = {5: 9, 6: 11}.get(location, location)
        kind, width = LOCATIONS[location]
        offset = base + (locat & 0x3FF)
        fix = r.byte()
        if fix & 0x80:                                  # frame by thread
            pass
        elif ((fix >> 4) & 7) < 3:
            r.index()
        if fix & 0x08:                                  # target by thread
            method, index = threads[(False, fix & 3)]
            method &= 3
        else:
            method, index = fix & 3, r.index()
        displacement = 0 if fix & 0x04 else r.number(4 if wide else 2)
        if kind in ("off32", "off16"):                  # the value in the data is part of the target
            displacement += int.from_bytes(segment.data[offset:offset + width], "little")
            segment.data[offset:offset + width] = bytes(width)
        if method == 0:
            target_kind, target = "seg", module.segments[index - 1].name
        elif method == 1:
            target_kind, target = "grp", module.groups[index - 1][0]
        else:
            target_kind, target = "ext", module.externals[index - 1]
        segment.fixups.append(Fixup(offset, kind, width, self_relative, target_kind, target, index - 1,
                                    displacement & 0xFFFFFFFF))


def linker_order(segment):
    """The fixups of a parsed segment in the order in which wlink takes them: record by record, each backwards."""
    return [f for _, group in itertools.groupby(segment.fixups, key=lambda f: f.record) for f in [*group][::-1]]


def parse(data):
    if data[:1] != b"\xf0":
        return [_module(data, 0)[0]]
    page = struct.unpack_from("<H", data, 1)[0] + 3
    modules, at = [], page
    while at < len(data) and data[at] in (0x80, 0x82):
        module, end = _module(data, at)
        modules.append(module)
        at = (end + page - 1) // page * page
    return modules


def load(path):
    with open(path, "rb") as file:
        return parse(file.read())


def _record(kind, body):
    head = struct.pack("<BH", kind, len(body) + 1) + body
    return head + bytes([-sum(head) & 0xFF])


def _name(text):
    raw = text.encode("cp437")
    return bytes([len(raw)]) + raw


def _index(i):
    return bytes([i]) if i < 0x80 else bytes([0x80 | i >> 8, i & 0xFF])


ALIGN_CODES = {1: 1, 2: 2, 16: 3, 256: 4, 4: 5}
LOCATION_CODES = {"byte": 0, "off16": 1, "sel16": 2, "ptr1616": 3, "off32": 9, "ptr1632": 11}


def _fixup(f, at, flat):
    """The FIXUP subrecord of F, which starts AT bytes into the data record before it."""
    locat = 0x8000 | (0 if f.self_relative else 0x4000) | LOCATION_CODES[f.kind] << 10 | at
    method = {"seg": 0, "grp": 1, "ext": 2}[f.target_kind]
    # The frame is the FLAT group when the module has one, else that of the target.
    frame = bytes([1 << 4 | method]) + _index(flat) if flat else bytes([5 << 4 | method])
    return struct.pack(">H", locat) + frame + _index(f.target_index + 1) + struct.pack("<I", f.displacement)


def write(module):
    """The object file of MODULE. Fixup.displacement is written into the record, so the data holds zero there."""
    out = [_record(0x80, _name(module.name))]
    names = [""]

    def lname(text):
        if text not in names:
            names.append(text)
        return names.index(text) + 1

    segments = [(lname(s.name), lname(s.class_name)) for s in module.segments]
    groups = [(lname(name), members) for name, members in module.groups]
    out.append(_record(0x96, b"".join(_name(n) for n in names)))
    empty = _index(1)                                   # the empty overlay name
    for segment, (name, class_name) in zip(module.segments, segments):
        combine = 5 if segment.class_name == "STACK" else 2                 # stack or public, 32-bit
        attributes = ALIGN_CODES[segment.align] << 5 | combine << 2 | 1
        out.append(_record(0x99, bytes([attributes]) + struct.pack("<I", segment.size) + _index(name)
                           + _index(class_name) + empty))
    for name, members in groups:
        out.append(_record(0x9A, _index(name) + b"".join(b"\xff" + _index(m + 1) for m in members)))
    for i in range(0, len(module.externals), 40):
        out.append(_record(0x8C, b"".join(_name(n) + b"\0" for n in module.externals[i:i + 40])))
    for public in module.publics:
        body = _index(0) + _index(public.segment + 1) + (b"\0\0" if public.segment < 0 else b"")
        out.append(_record(0xB7 if public.local else 0x91,
                           body + _name(public.name) + struct.pack("<I", public.offset) + b"\0"))
    flat = [name for name, _ in module.groups].index("FLAT") + 1 if any(n == "FLAT" for n, _ in module.groups) else 0
    for number, segment in enumerate(module.segments, 1):
        fixups = sorted(segment.fixups, key=lambda f: f.offset)
        if module.keep_order:
            for at in range(0, len(segment.data), 1024):
                out.append(_record(0xA1, _index(number) + struct.pack("<I", at) + bytes(segment.data[at:at + 1024])))
            for f in segment.fixups:
                out.append(_record(0xA1, _index(number) + struct.pack("<I", f.offset)
                                   + bytes(segment.data[f.offset:f.offset + f.width])))
                out.append(_record(0x9D, _fixup(f, 0, flat)))
            continue
        at = 0
        while at < len(segment.data):
            end = min(at + 1024, len(segment.data))
            for f in fixups:
                if f.offset < end < f.offset + f.width:      # a fixup does not cross two records
                    end = f.offset
            out.append(_record(0xA1, _index(number) + struct.pack("<I", at) + bytes(segment.data[at:end])))
            body = b"".join(_fixup(f, f.offset - at, flat) for f in fixups if at <= f.offset < end)
            if body:
                out.append(_record(0x9D, body))
            at = end
    if module.start:
        segment, offset = module.start
        out.append(_record(0x8B, b"\xc1\x50" + _index(segment + 1) + struct.pack("<I", offset)))
    else:
        out.append(_record(0x8A, b"\0"))
    return b"".join(out)
