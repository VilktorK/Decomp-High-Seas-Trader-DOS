#!/usr/bin/env python3
"""The original's results for tests/platform/print.c: its sprintf (0x712B1) and itoa (0x715A0), run in Unicorn.

Usage (run by tools/check_platform.sh, sandboxed): print.py OUTPUT_FOLDER

The start of the program is run first, as far as the formatting goes: __init_8087 (0x7BEF0) sets the x87 control word
that the program keeps (0x127F, 53-bit precision), and __setefgfmt (0x7BC18) installs the float formatter. Before each
call, __init_8087 runs again, so the x87 starts from the same state every time.

Every format string that the EXE holds (the strings with a % in its data) gets several argument sets. Our own formats
cover the flags, width and precision, and a float sweep gives many values to the float conversions. Writes vectors.txt
into OUTPUT_FOLDER, one vector per line, fields separated by tabs:

    F  format(hex)  signature  argument...  output(hex)  count
    I  value  radix  text(hex)

A signature has a letter per argument: i (int), u (unsigned), s (char *), f (double). An argument is a decimal number
for i and u, the hex bytes of the string for s ("-" for NULL), and the 16 hex digits of the double's bits for f.
"""
import random
import re
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_X86, UC_MODE_32, Uc
from unicorn.x86_const import (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_EAX, UC_X86_REG_EBX, UC_X86_REG_EDX,
                               UC_X86_REG_ES, UC_X86_REG_ESP, UC_X86_REG_FS, UC_X86_REG_GDTR, UC_X86_REG_GS,
                               UC_X86_REG_SS)

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/mapping"))
from image import Image                                         # noqa: E402

LOAD = 0x400000                 # the objects stand this far above their LE addresses, as in tools/oracle/machine.py
MEMORY = 0x400000
GDT = 0x1000
STACK_TOP = LOAD + 0x20FF00
WORK = LOAD + 0x300000          # the format and the strings of one call
OUTPUT = LOAD + 0x308000        # the output of one call
OUTPUT_SIZE = 0x8000
RETURN = LOAD + 0x0FFFF0        # a return address that the emulator stops at; never executed
SPRINTF, ITOA, SETEFGFMT, INIT_8087 = 0x712B1, 0x715A0, 0x7BC18, 0x7BEF0
SEED = 20261224
SETS = 40                       # argument sets per format string
SWEEP = 3000                     # values per float format of the sweep

EXTRA_FORMATS = [b"%d", b"%5d", b"%-5d|", b"%05d", b"%+d", b"% d", b"%.5d", b"%8.5d", b"%x", b"%#x", b"%X", b"%#X",
                 b"%08X", b"%u", b"%10u", b"%-10u|", b"%s", b"%10s", b"%-10s|", b"%.3s", b"%5.1s|", b"%c", b"%3c|",
                 b"%f", b"%8.2f", b"%-8.2f|", b"%08.3f", b"%+.1f", b"% .2f", b"%#.0f", b"%.0f", b"%.10f", b"%.20f",
                 b"%*d", b"%-*d|", b"%.*f", b"%hd", b"%hu", b"%ld", b"%lu", b"%%", b"%5%", b"%q", b"abc", b"",
                 b"%d %s %f %X %c %%", b"%*.*f|", b"%+5.1f|", b"%-+7d|", b"%0.3u", b"%.0d", b"%.0x",
                 b"%.37f", b"%20.15f", b"%-30.2f|", b"%030.20f"]
SWEEP_FORMATS = [b"%f", b"%.0f", b"%.2f", b"%.1f", b"%.10f", b"%8.3f", b"%+.2f", b"%s%.2f  %s0.3 %s"]
# The original's fixed writer runs past its 40-byte buffer for a precision of 38 or more when the value is below 1
# (the overflow reaches the pointer of the output); no format with such a precision is tested.

CONVERSIONS = {ord("d"): "i", ord("i"): "i", ord("c"): "i", ord("u"): "u", ord("x"): "u", ord("X"): "u",
               ord("s"): "s", ord("f"): "f"}


def exe_formats(image):
    """Every string of the data object that holds a %, as the EXE has it (NUL-terminated, printable runs)."""
    data = image.objects[1]
    raw = bytes(data.data[:data.stored])
    found = []
    for match in re.finditer(rb"[\x09\x0a\x0d\x20-\x7e\x80-\xff]{2,}\x00", raw):
        text = match.group(0)[:-1]
        if b"%" in text:
            found.append(text)
    return found


def roles(fmt):
    """The arguments of a format, as (kind, role) pairs, in the order sprintf takes them."""
    out = []
    i = 0
    while i < len(fmt):
        if fmt[i] != ord("%"):
            i += 1
            continue
        i += 1
        while i < len(fmt) and fmt[i] in b"-+ #0":
            i += 1
        if i < len(fmt) and fmt[i] == ord("*"):
            out.append(("i", "width"))
            i += 1
        else:
            while i < len(fmt) and 0x30 <= fmt[i] <= 0x39:
                i += 1
        if i < len(fmt) and fmt[i] == ord("."):
            i += 1
            if i < len(fmt) and fmt[i] == ord("*"):
                out.append(("i", "precision"))
                i += 1
            else:
                while i < len(fmt) and 0x30 <= fmt[i] <= 0x39:
                    i += 1
        if i < len(fmt) and fmt[i] in b"hlwLNF":
            i += 1
        if i >= len(fmt):
            break
        conversion = fmt[i]
        i += 1
        if conversion in CONVERSIONS:
            out.append((CONVERSIONS[conversion], chr(conversion)))
    return out


def bits_to_double(bits):
    return struct.unpack("<d", struct.pack("<Q", bits))[0]


def random_double(rng):
    """Values that exercise the rounding: exact binary fractions, decimal ties, the sizes around the powers of ten,
    the special values, and any bit pattern."""
    special = [0.0, -0.0, 1.0, -1.0, 0.5, 2.5, 0.125, 0.005, 1234.5678, -98765.4321, 1e-7, 1e15, 1e20, 1e30,
               float("inf"), float("-inf"), float("nan"), 0.045, 99.995, 1.5, -2.5, 3.14159, 2.0 ** -1074,
               2.0 ** -1022, 1.7976931348623157e308, 9.995, 0.0995, 999999.5, 38.015625, 44.9033203125]
    choice = rng.random()
    if choice < 0.15:
        return rng.choice(special)
    if choice < 0.35:
        return rng.randrange(-100000, 100000) / 1024.0
    if choice < 0.6:
        return rng.randrange(-10 ** 7, 10 ** 7) / (10.0 ** rng.randrange(0, 9))
    if choice < 0.8:
        return rng.uniform(-1.0, 1.0) * 10.0 ** rng.randrange(-12, 40)
    return bits_to_double(rng.getrandbits(64))


def random_value(rng, role, kind):
    if role == "width":
        return rng.randrange(-12, 13)
    if role == "precision":
        return rng.randrange(-3, 13)
    if kind == "i":
        if role == "c":
            return rng.choice([rng.randrange(0x20, 0x7F), rng.randrange(1, 256)])
        return rng.choice([0, 1, -1, 7, 42, 255, -1234, 99999, 2 ** 31 - 1, -2 ** 31,
                           rng.randrange(-2 ** 31, 2 ** 31), rng.randrange(-1000, 1000)])
    if kind == "u":
        return rng.choice([0, 1, 9, 10, 255, 4096, 65535, 65536, 2 ** 31, 2 ** 32 - 1, rng.randrange(2 ** 32)])
    if kind == "s":
        choice = rng.random()
        if choice < 0.08:
            return None
        if choice < 0.15:
            return b""
        if choice < 0.3:
            return bytes(rng.randrange(1, 256) for _ in range(rng.randrange(1, 21)))
        if choice < 0.36:
            return bytes(rng.randrange(0x20, 0x7F) for _ in range(rng.randrange(100, 200)))
        return bytes(rng.randrange(0x20, 0x7F) for _ in range(rng.randrange(1, 31)))
    return random_double(rng)


def descriptor(base, limit, access, flags=0x4):
    if limit > 0xFFFFF:
        limit, flags = limit >> 12, flags | 0x8
    return struct.pack("<HHBBBB", limit & 0xFFFF, base & 0xFFFF, (base >> 16) & 0xFF, access,
                       (limit >> 16) | flags << 4, (base >> 24) & 0xFF)


class Oracle:
    """The original in one Unicorn machine: the objects, flat segments, and the start of the formatting."""

    def __init__(self, image):
        self.image = image
        uc = self.uc = Uc(UC_ARCH_X86, UC_MODE_32)
        uc.mem_map(0, 0x10000)
        uc.mem_map(LOAD, MEMORY)
        for o in image.objects:
            uc.mem_write(LOAD + o.base, bytes(o.data[:o.stored]))
        for site, fixup in image.fixups.items():
            uc.mem_write(LOAD + site, struct.pack("<I", LOAD + fixup.target))
        table = bytearray(8 * 512)
        table[8:16] = descriptor(0, 0xFFFFFFFF, 0x9A)
        table[16:24] = descriptor(0, 0xFFFFFFFF, 0x92)
        uc.mem_write(GDT, bytes(table))
        uc.reg_write(UC_X86_REG_GDTR, (0, GDT, len(table) - 1, 0))
        for register, selector in ((UC_X86_REG_CS, 0x08), (UC_X86_REG_DS, 0x10), (UC_X86_REG_SS, 0x10),
                                   (UC_X86_REG_ES, 0x10), (UC_X86_REG_FS, 0), (UC_X86_REG_GS, 0)):
            uc.reg_write(register, selector)
        self.start()
        self.call(LOAD + SETEFGFMT, [])

    def start(self):
        """__init_8087: the x87 state of the startup (it also resets the x87 before each call)."""
        self.call(LOAD + INIT_8087, [])

    def call(self, entry, words):
        """Calls a function with the words on the stack (cdecl), runs until it returns, returns EAX."""
        uc = self.uc
        sp = STACK_TOP
        blob = b"".join(struct.pack("<I", w & 0xFFFFFFFF) for w in words)
        sp -= len(blob)
        uc.mem_write(sp, blob)
        sp -= 4
        uc.mem_write(sp, struct.pack("<I", RETURN))
        uc.reg_write(UC_X86_REG_ESP, sp)
        uc.emu_start(entry, RETURN, timeout=60 * 1000 * 1000)
        return uc.reg_read(UC_X86_REG_EAX)

    def sprintf(self, fmt, args):
        """args: (kind, value) pairs as they are pushed. Returns (output bytes, count)."""
        uc = self.uc
        self.start()
        uc.mem_write(OUTPUT, b"\0" * 4096)
        uc.mem_write(WORK, fmt + b"\0")
        words = [OUTPUT, WORK]
        cursor = WORK + 0x1000
        for kind, value in args:
            if kind == "s":
                if value is None:
                    words.append(0)
                else:
                    uc.mem_write(cursor, value + b"\0")
                    words.append(cursor)
                    cursor += len(value) + 1
            elif kind == "f":
                bits = struct.unpack("<Q", struct.pack("<d", value))[0]
                words.extend([bits & 0xFFFFFFFF, bits >> 32])
            else:
                words.append(value & 0xFFFFFFFF)
        count = self.call(LOAD + SPRINTF, words)
        raw = bytes(uc.mem_read(OUTPUT, OUTPUT_SIZE))
        return raw.split(b"\0", 1)[0], count

    def itoa(self, value, radix):
        uc = self.uc
        uc.mem_write(OUTPUT, b"\0" * 64)
        uc.reg_write(UC_X86_REG_EAX, value & 0xFFFFFFFF)
        uc.reg_write(UC_X86_REG_EDX, OUTPUT)
        uc.reg_write(UC_X86_REG_EBX, radix)
        sp = STACK_TOP - 4
        uc.mem_write(sp, struct.pack("<I", RETURN))
        uc.reg_write(UC_X86_REG_ESP, sp)
        uc.emu_start(LOAD + ITOA, RETURN, timeout=60 * 1000 * 1000)
        return bytes(uc.mem_read(OUTPUT, 64)).split(b"\0", 1)[0]


def encode_argument(kind, value):
    if kind in ("i", "u"):
        return str(value)
    if kind == "s":
        return "-" if value is None else value.hex()
    return "%016x" % struct.unpack("<Q", struct.pack("<d", value))[0]


def vector(oracle, rng, fmt, shape):
    values = [(kind, random_value(rng, role, kind)) for kind, role in shape]
    text, count = oracle.sprintf(fmt, values)
    signature = "".join(kind for kind, _ in shape)
    fields = ["F", fmt.hex(), signature]
    fields += [encode_argument(kind, value) for kind, value in values]
    fields += [text.hex(), str(count)]
    return "\t".join(fields)


def main():
    folder = Path(sys.argv[1])
    image = Image(ROOT / "original/HST.EXE")
    oracle = Oracle(image)
    rng = random.Random(SEED)
    lines = []
    for fmt in exe_formats(image) + EXTRA_FORMATS:
        shape = roles(fmt)
        for _ in range(SETS if shape else 1):
            lines.append(vector(oracle, rng, fmt, shape))
    for fmt in SWEEP_FORMATS:
        shape = roles(fmt)
        for _ in range(SWEEP):
            lines.append(vector(oracle, rng, fmt, shape))
    for value in [0, 1, -1, 2, -2, 9, 10, 15, 16, 255, -255, 65535, -65536, 2 ** 31 - 1, -2 ** 31,
                  rng.randrange(-2 ** 31, 2 ** 31), rng.randrange(-2 ** 31, 2 ** 31), rng.randrange(2 ** 32)]:
        for radix in (2, 3, 7, 8, 10, 12, 16):
            text = oracle.itoa(value, radix)
            lines.append("\t".join(["I", str(value), str(radix), text.hex()]))
    (folder / "vectors.txt").write_text("\n".join(lines) + "\n")
    print(f"{len(lines)} vectors")


if __name__ == "__main__":
    main()
