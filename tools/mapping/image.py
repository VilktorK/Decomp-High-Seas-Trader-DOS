"""The original HST.EXE: the LE module inside it, its two objects, and its fixups.

`Image` reads the linked MZ file behind the DOS/4GW extender, loads both objects at their link addresses, and
applies the fixups. All project addresses are those linear addresses.
"""
import bisect
import hashlib
import struct
from dataclasses import dataclass
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXE = ROOT / "original/HST.EXE"
SHA256 = "e8228aff47436fc841c0818e0644cdd71df2d0e68587e1a40320f0163d1b7308"
MZ = 0x26654                    # the linker's own output starts here, behind the extender
CODE, DATA = 0x10000, 0x90000
STACK_CHECK = 0x6C883


@dataclass
class Object:
    base: int
    size: int                   # size in memory
    flags: int
    stored: int                 # bytes that come from the file, the rest is zero
    offset: int                 # file offset of the first byte
    data: bytearray             # as in the file, with the fixups applied


@dataclass(frozen=True)
class Fixup:
    target: int
    kind: str                   # "off32", "rel32", "off16", "sel16", "ptr1616", "ptr1632", "byte"
    width: int


KINDS = {0: ("byte", 1), 2: ("sel16", 2), 3: ("ptr1616", 4), 5: ("off16", 2), 6: ("ptr1632", 6), 7: ("off32", 4),
         8: ("rel32", 4)}


class Image:
    def __init__(self, path=EXE):
        if not path.exists():
            raise SystemExit(f"{path} is missing. Copy the files of your High Seas Trader into original/ (README.md).")
        self.data = path.read_bytes()
        if hashlib.sha256(self.data).hexdigest() != SHA256:
            raise SystemExit(f"{path} is not the known HST.EXE")
        le = MZ + struct.unpack_from("<I", self.data, MZ + 0x3C)[0]
        if self.data[le:le + 2] != b"LE":
            raise SystemExit("no LE header")
        self.le = le
        field = lambda at: struct.unpack_from("<I", self.data, le + at)[0]
        self.pages, self.page_size, self.last_page = field(0x14), field(0x28), field(0x2C)
        object_table, object_count, page_map = le + field(0x40), field(0x44), le + field(0x48)
        fixup_pages, fixup_records, data_pages = le + field(0x68), le + field(0x6C), MZ + field(0x80)
        self.objects, numbers = [], []
        for i in range(object_count):
            size, base, flags, first, count, _ = struct.unpack_from("<6I", self.data, object_table + 24 * i)
            content, pages = bytearray(), []
            for index in range(first - 1, first - 1 + count):
                entry = self.data[page_map + 4 * index:page_map + 4 * index + 4]
                number = int.from_bytes(entry[:3], "big")
                if entry[3] != 0:
                    raise SystemExit(f"page {index + 1} has the unknown kind {entry[3]}")
                length = self.last_page if number == self.pages else self.page_size
                at = data_pages + (number - 1) * self.page_size
                content += self.data[at:at + length]
                pages.append((index, base + (index - first + 1) * self.page_size))
            stored = min(len(content), size)
            offset = data_pages + (int.from_bytes(self.data[page_map + 4 * (first - 1):][:3], "big") - 1) * self.page_size
            self.objects.append(Object(base, size, flags, stored, offset, content[:stored] + bytearray(size - stored)))
            numbers.append(pages)
        self.entry = self.objects[field(0x18) - 1].base + field(0x1C)
        self.stack = self.objects[field(0x20) - 1].base + field(0x24)
        self.fixups = {}
        for pages in numbers:
            for index, address in pages:
                start, end = struct.unpack_from("<II", self.data, fixup_pages + 4 * index)
                self._page(address, fixup_records + start, fixup_records + end)
        for site, fixup in self.fixups.items():
            if fixup.kind == "off32":
                self._patch(site, struct.pack("<I", fixup.target))
            elif fixup.kind == "off16":
                self._patch(site, struct.pack("<H", fixup.target & 0xFFFF))
        self.sites = sorted(self.fixups)

    def _page(self, page, at, end):
        data = self.data
        while at < end:
            source, flags = data[at], data[at + 1]
            at += 2
            if flags & 3:
                raise SystemExit("imports and entry table fixups are not expected")
            count = 1
            if source & 0x20:
                count, at, offsets = data[at], at + 1, None
            else:
                offsets = [struct.unpack_from("<h", data, at)[0]]
                at += 2
            if flags & 0x40:
                number, at = struct.unpack_from("<H", data, at)[0], at + 2
            else:
                number, at = data[at], at + 1
            kind, width = KINDS[source & 0x0F]
            target = 0
            if kind != "sel16":
                if flags & 0x10:
                    target, at = struct.unpack_from("<I", data, at)[0], at + 4
                else:
                    target, at = struct.unpack_from("<H", data, at)[0], at + 2
            if offsets is None:
                offsets = list(struct.unpack_from(f"<{count}h", data, at))
                at += 2 * count
            for offset in offsets:
                self.fixups[page + offset] = Fixup(self.objects[number - 1].base + target, kind, width)

    def _patch(self, address, raw):
        for o in self.objects:
            if o.base <= address < o.base + o.stored:
                o.data[address - o.base:address - o.base + len(raw)] = raw

    def object(self, address):
        for o in self.objects:
            if o.base <= address < o.base + o.size:
                return o
        return None

    def section(self, address):
        o = self.object(address)
        return None if o is None else "code" if o.base == CODE else "data" if address < o.base + o.stored else "bss"

    def read(self, address, size):
        o = self.object(address)
        return bytes(o.data[address - o.base:address - o.base + size]) if o else b""

    def u32(self, address):
        return struct.unpack("<I", self.read(address, 4))[0]

    def text(self, address):
        """The string at ADDRESS, or None when the bytes there don't read as text."""
        if self.section(address) != "data":
            return None
        raw = self.read(address, 2048).split(b"\0", 1)[0]
        if len(raw) < 2 or any(c < 32 and c not in b"\t\r\n" for c in raw):
            return None
        return raw.decode("cp437")

    def fixups_in(self, start, end):
        """The fixups whose operand starts in [start, end), as (site, Fixup)."""
        for i in range(bisect.bisect_left(self.sites, start), bisect.bisect_left(self.sites, end)):
            yield self.sites[i], self.fixups[self.sites[i]]
