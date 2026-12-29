"""The vectors of tests/platform/scan.c: the original's fscanf run in Unicorn on the game's text files and on
synthetic ones.

    python3 tests/platform/scan.py <output folder>

The runtime of the image has fscanf_, fgetc_ and ungetc_ at fixed addresses. The game starts, is stopped at its
main, and then each file is opened with fopen_ (mode "rt", as the game opens them) and read with fscanf_ through
the DOS calls of tools/oracle/machine.py. After every call the next byte of the stream is read with fgetc_ and
pushed back with ungetc_, so the file position is part of the record.

Output: vectors.txt, one line per file and per call (hex fields are the bytes of the text):
    file <origin> <name>                        origin orig: the game folder, out: the output folder
    step <hex format> <return> <next> <value>   one value per conversion: an int for %d, hex text for %s
                                                ('-' for empty text); next is -1 at the end of the input
Each call starts with zeroed storage, so a value that the call does not store is zero in both.
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/oracle"))
from machine import CALLBACK_END, LOAD, Machine, Stop              # noqa: E402
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_ESP   # noqa: E402

MAIN = 0x31F23                  # the game's main: the start-up is done here
FOPEN, FSCANF, FGETC, UNGETC = 0x71A13, 0x71B19, 0x7AC57, 0x7AD86
SLOT, SLOTS = 8192, 16          # storage of one conversion, and the most conversions of a format
TEXT_BYTES = set(range(9, 14)) | {26} | set(range(32, 127))
FIFTEEN = " ".join(["%d"] * 15)

# The game's own calls, as the units call fscanf_: the format of each call, in order, with the loop counts.
GAME = {
    "4DELAY.TXT": ["%d"] * 25,
    "PDELAY.TXT": ["%d"] * 25,
    "BASE1.TXT": ["%s", FIFTEEN, "%d %d", FIFTEEN, "%d %d %d", FIFTEEN, FIFTEEN] * 62,
    "PCOORDS.TXT": ["%d %d %d %d %d %d"] * 62,
    "WIND.TXT": ["%d %d %d"] * 68,
    "CHARTS.TXT": ["%s %d %d %d %d"] * 20,
    "P_AREAS.TXT": ["%d %d"] * 485,
}
GENERIC = ["%d", "%s", "%d %d", "%d %d %d", "%s %d %d %d %d", "%d %d %d %d %d %d"]
# A fixed run of mixed calls: it goes on past the end of the input and past mismatches, so calls after both are checked.
MIXED = ["%d", "%s", "%d %d", "%s %d %d %d %d", "%d,%d", "%d%%%d", "%d\n%d", "%d %d %d %d %d %d"] * 5
SYNTHETIC_FORMATS = ["%d", "%s", "%d %d", "%d,%d", "%d%%%d", "%d\n%d", "%s %d", "%d%d", "%d\t%d", "%d %d %d %d"]
# A 0x1A is put at the end of a file only. The original reads on past a Ctrl-Z (its next read gives the byte after
# it), but a stdio stream latches the end, and RtFopen's text stream does too; no game file has a 0x1A.
SYNTHETIC = [
    b"  \t\r\n 42\r\n-17 +5 -0 007 2147483647 -2147483648 2147483648 4294967297 99999999999 \r\n",
    b"--5 + - 5 +-5 5- 12abc abc 0x1F 1.5 9,8\n",
    b"5 6\x1a",
    b"\r\r\n7\r\r8 \r9\r\n\r",
    b"",
    b"   \t\r\n  ",
    b"alpha\tbeta\x0bgamma\x0cdelta\r\nomega\xa0x  \xff end\n\xe9t\xe9",
    b"5\xa06 5\xff6 5\x806 \x7f9",
    b"-\n+\n-",
    b"1,2 3 ,4\n5,\n6,7",
    b"4294967295 -4294967295 1e5 0777 0xff -2147483649 -0 +0 +",
    b"12 13\r\n14",
    b"x 1 y 2\r\n z 3",
    b"7\r\n\x1a",
    b"8\r",
    b"\r\n\r\n",
    b"a" * 300 + b" 1 b\r\n2",
]


def conversions(format):
    """The kinds of the conversions of FORMAT, 'd' or 's'. Only the first may be 's' (the test's dispatch)."""
    kinds, i = [], 0
    while i < len(format):
        if format[i] == "%":
            i += 1
            if i < len(format) and format[i] == "%":
                i += 1
                continue
            kind = format[i] if i < len(format) else ""
            if kind not in ("d", "s") or len(kinds) >= SLOTS:
                raise SystemExit(f"format {format!r} is not one the test replays")
            kinds.append(kind)
        i += 1
    if "s" in kinds[1:]:
        raise SystemExit(f"format {format!r} has %s after the first conversion")
    return kinds


class Stub:
    """The replay of the oracle without events: only the files that the test adds."""
    events, sets, options = [], [], []

    def __init__(self, files):
        self.files = files


class Scanner:
    def __init__(self, machine):
        self.m, self.uc = machine, machine.uc
        self.arena = machine.allocate(1 << 16)
        self.arena_used = 0
        self.slots = machine.allocate(SLOTS * SLOT)
        self.addresses = {}

    def text(self, data):
        """The address of DATA with a NUL, in the arena (the same string is written once)."""
        if data in self.addresses:
            return self.addresses[data]
        at = self.arena + self.arena_used
        self.uc.mem_write(at, data + b"\0")
        self.arena_used += len(data) + 1
        self.addresses[data] = at
        return at

    def call(self, address, args=(), eax=None, edx=None):
        """A call of the original with stack arguments (the C convention of the runtime's fscanf_), or the
        registers that the runtime's other functions take. It returns EAX."""
        uc = self.uc
        saved = uc.reg_read(UC_X86_REG_ESP)
        words = [LOAD + CALLBACK_END, *args]
        sp = (saved - 0x1000 - 4 * len(words)) & ~0xF
        uc.mem_write(sp, b"".join(struct.pack("<I", w & 0xFFFFFFFF) for w in words))
        uc.reg_write(UC_X86_REG_ESP, sp)
        if eax is not None:
            uc.reg_write(UC_X86_REG_EAX, eax & 0xFFFFFFFF)
        if edx is not None:
            uc.reg_write(UC_X86_REG_EDX, edx & 0xFFFFFFFF)
        uc.emu_start(LOAD + address, LOAD + CALLBACK_END)
        if self.m.failure is not None:
            raise self.m.failure
        result = uc.reg_read(UC_X86_REG_EAX)
        uc.reg_write(UC_X86_REG_ESP, saved)
        return result

    @staticmethod
    def signed(value):
        return struct.unpack("<i", struct.pack("<I", value & 0xFFFFFFFF))[0]

    def open(self, dos_name):
        handle = self.call(FOPEN, eax=self.text(dos_name.encode("ascii")), edx=self.text(b"rt"))
        if handle == 0:
            raise SystemExit(f"the original cannot open {dos_name}")
        return handle

    def step(self, file, format):
        kinds = conversions(format)
        self.uc.mem_write(self.slots, bytes(len(kinds) * SLOT))
        args = [file, self.text(format.encode("ascii"))] + [self.slots + i * SLOT for i in range(len(kinds))]
        result = self.signed(self.call(FSCANF, args))
        values = []
        for i, kind in enumerate(kinds):
            at = self.slots + i * SLOT
            if kind == "d":
                values.append(str(struct.unpack("<i", bytes(self.uc.mem_read(at, 4)))[0]))
            else:
                text = bytes(self.uc.mem_read(at, SLOT)).split(b"\0", 1)[0]
                values.append(text.hex() if text else "-")
        following = self.signed(self.call(FGETC, eax=file))
        if following != -1:
            self.call(UNGETC, eax=following, edx=file)
        return result, following, values

    def scenario(self, lines, origin, name, formats, repeat=False):
        """Reads NAME with the calls of FORMATS (in order), or with FORMATS[0] until a call returns 0 or less."""
        file = self.open(name.upper().replace("/", "\\"))
        lines.append(f"file {origin} {name}")
        plan = iter(formats) if not repeat else (formats[0] for _ in range(200))
        for format in plan:
            result, following, values = self.step(file, format)
            lines.append(" ".join(["step", format.encode("ascii").hex(), str(result), str(following), *values]).rstrip())
            if repeat and result <= 0:
                break
        # The stream stays open: in this emulator fclose_ reads an unmapped address (0x775C089, cause not
        # looked into), so the streams are not closed. Nothing after the scan reads them, and each scenario opens its own.


def main():
    out = Path(sys.argv[1])
    synthetic = {}
    for i, data in enumerate(SYNTHETIC, 1):
        name = f"syn{i:02d}.txt"
        (out / name).write_bytes(data)
        synthetic[f"SYN{i:02d}.TXT"] = out / name
    machine = Machine(Stub(synthetic), ROOT / "original", out)

    def stop_at_main():
        raise Stop("main")
    machine.hook(MAIN, stop_at_main)
    machine.uc.emu_start(LOAD + machine.image.entry, LOAD + CALLBACK_END)
    if str(machine.failure) != "main":
        raise SystemExit(f"the game did not reach main: {machine.failure}")
    machine.failure = None
    scanner = Scanner(machine)
    lines = []

    texts = sorted(p.relative_to(ROOT / "original").as_posix() for p in (ROOT / "original").rglob("*")
                   if p.is_file() and p.stat().st_size and set(p.read_bytes()) <= TEXT_BYTES)
    for name in texts:
        if name in GAME:
            scanner.scenario(lines, "orig", name, GAME[name])
        for format in GENERIC:
            scanner.scenario(lines, "orig", name, [format], repeat=True)
        scanner.scenario(lines, "orig", name, MIXED)
    for i in range(1, len(SYNTHETIC) + 1):
        for format in SYNTHETIC_FORMATS:
            scanner.scenario(lines, "out", f"syn{i:02d}.txt", [format], repeat=True)
        scanner.scenario(lines, "out", f"syn{i:02d}.txt", MIXED)
    (out / "vectors.txt").write_text("".join(line + "\n" for line in lines))
    print(f"{len(texts)} game text files, {len(SYNTHETIC)} synthetic, {sum(l.startswith('step') for l in lines)} calls")


if __name__ == "__main__":
    main()
