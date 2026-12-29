#!/usr/bin/env python3
"""Vectors for tests/platform/files.c, taken from the original's own code run under Unicorn.

    tests/platform/files.py <output folder>      (run inside tools/sandbox.sh by tools/check_tests.py)

It writes into the output folder:
  names.txt   every 8.3 file name that the EXE holds: "NAME PATH..." with the DOS paths of the files of the original
              folder that have the name (a name with no such file has only NAME)
  watcom.txt  what the original gives for text reads: "F name hex" for a fixture of the output folder, "O name hex"
              for a file of the original folder, "-" where its fopen gives NULL
  fixtures/   the text fixtures that the original reads
  write/      the folder that the C test writes into

The original runs in tools/oracle's Machine. Its fopen is the core of rt_fopen at 0x71933 (name in eax, mode in
edx, FILE in ecx), its getc rt_fgetc at 0x7AC57, its putc rt_fputc at 0x7264F and its close at 0x71B3B. The DOS
calls read the fixtures and the original folder; nothing is written except into the output folder.
"""
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/mapping"))
sys.path.insert(0, str(ROOT / "tools/oracle"))

from image import Image                                 # noqa: E402
from machine import CALLBACK_END, LOAD, Machine         # noqa: E402

FOPEN, FGETC, FPUTC, FFLUSH = 0x71933, 0x7AC57, 0x7264F, 0x727BD
BUFFER = 0x400
ORIGINAL = ROOT / "original"
FIXTURES = {
    "t_basic.txt": b"one\r\ntwo\r\n\x1Athree\r\n",
    "t_lone_cr.txt": b"a\rb\r\r\nc\rd",
    "t_cr_end.txt": b"x\r",
    "t_ctrlz_first.txt": b"\x1Aabc\r\n",
    "t_lf_only.txt": b"p\nq\n",
    "t_empty.txt": b"",
    "t_ctrlz_last.txt": b"end\x1A",
    "t_cr_ctrlz.txt": b"k\r\x1Al",
    "t_crlf_pairs.txt": b"1\r\n2\r\n3\r\n",
}
ORIGINAL_TEXTS = ["ART.TXT", "BASE1.TXT", "P_AREAS.TXT", "PCOORDS.TXT", "CHARTS.TXT", "WIND.TXT", "PDELAY.TXT",
                  "4DELAY.TXT", "HST_DOX.TXT", "GO.BAT", "INSTALL.DEF", "NOFILE.TXT"]
DOS_NAME = re.compile(rb"[A-Za-z0-9_]{1,8}\.[A-Za-z0-9]{1,3}")


class Replay:
    """What the Machine reads from a replay: no events, no sets, the fixture files, no options."""

    def __init__(self, files):
        self.events, self.sets, self.options, self.files = [], [], [], files


def call(machine, address, **registers):
    """Calls the function at address with registers set, as the original's callers do, and returns eax."""
    saved = machine.get("esp")
    esp = saved - 8
    machine.uc.mem_write(esp, struct.pack("<I", LOAD + CALLBACK_END))
    machine.put("esp", esp)
    for name, value in registers.items():
        machine.put(name, value)
    machine.uc.emu_start(LOAD + address, LOAD + CALLBACK_END)
    if machine.failure is not None:
        raise RuntimeError(f"the original stopped in the function at 0x{address:05X}: {machine.failure}")
    result = machine.get("eax")
    machine.put("esp", saved)
    return result


def put_string(machine, text):
    data = text.encode("cp437") + b"\0"
    address = machine.allocate(len(data))
    machine.uc.mem_write(address, data)
    return address


def open_stream(machine, name, mode):
    """The FILE of the original's fopen, or 0. Its buffer is one of ours: the C runtime's own heap is not
    started here, and a stream only needs its buffer pointer, its size and its handle."""
    block = machine.allocate(0x40)
    if call(machine, FOPEN, eax=put_string(machine, name), edx=put_string(machine, mode), ecx=block) == 0:
        return 0
    buffer = machine.allocate(BUFFER)
    for offset, value in ((0x00, buffer), (0x04, 0), (0x08, buffer), (0x14, BUFFER)):
        machine.uc.mem_write(block + offset, struct.pack("<I", value))
    return block


def original_read(machine, name):
    """The bytes that the original's fopen(name, "rt") and getc read, or None when fopen gives NULL."""
    block = open_stream(machine, name, "rt")
    if block == 0:
        return None
    out = bytearray()
    while len(out) < 1 << 20:
        c = call(machine, FGETC, eax=block)
        if c == 0xFFFFFFFF:
            break
        out.append(c & 0xFF)
    return bytes(out)


def hex_text(data):
    """The bytes as hex, "." for none of them and "-" for NULL from fopen."""
    if data is None:
        return "-"
    return data.hex() if data else "."


def original_write(machine, name, data):
    """The bytes that the original's fopen(name, "wt"), putc and fclose leave in the file."""
    block = open_stream(machine, name, "wt")
    if block == 0:
        raise RuntimeError(f"the original cannot create {name}")
    for c in data:
        call(machine, FPUTC, eax=c, edx=block)
    call(machine, FFLUSH, eax=block)
    return bytes(machine.files[name.upper()])


def dos_names():
    """Every NUL-terminated string of the data that is a DOS 8.3 file name."""
    image = Image(ORIGINAL / "HST.EXE")
    names = set()
    for obj in image.objects:
        for piece in bytes(obj.data[:obj.stored]).split(b"\0"):
            if DOS_NAME.fullmatch(piece):
                names.add(piece.decode("ascii"))
    return sorted(names)


def tree_index():
    """The files of the original folder by name in capitals, with their DOS paths."""
    index = {}
    for path in sorted(ORIGINAL.rglob("*")):
        if path.is_file():
            dos_path = "\\".join(part.upper() for part in path.relative_to(ORIGINAL).parts)
            index.setdefault(path.name.upper(), []).append(dos_path)
    return index


def main():
    out = Path(sys.argv[1])
    fixtures = out / "fixtures"
    fixtures.mkdir(parents=True, exist_ok=True)
    (out / "write").mkdir(exist_ok=True)
    files = {}
    for name, data in FIXTURES.items():
        (fixtures / name).write_bytes(data)
        files["FIXTURES/" + name.upper()] = fixtures / name

    index = tree_index()
    names = dos_names()
    with (out / "names.txt").open("w") as file:
        for name in names:
            file.write(" ".join([name] + index.get(name.upper(), [])) + "\n")
    found = sum(1 for name in names if name.upper() in index)
    print(f"{len(names)} file names of the EXE, {found} of them in the original folder")

    machine = Machine(Replay(files), ORIGINAL, out)
    lines = []
    for kind, name in [("F", "fixtures/" + n) for n in FIXTURES] + [("O", n) for n in ORIGINAL_TEXTS]:
        data = original_read(machine, name)
        lines.append(f"{kind} {name} {hex_text(data)}")
    (out / "watcom.txt").write_text("\n".join(lines) + "\n")
    print(f"{len(lines)} text reads of the original, under Unicorn")

    # The text write of the original, checked here: LF becomes CR LF, CR stays as it is.
    written = original_write(machine, "WRITE.TXT", b"a\nb\n")
    assert written == b"a\r\nb\r\n", written
    written = original_write(machine, "WRITE2.TXT", b"x\ry\n")
    assert written == b"x\ry\r\n", written
    print("text writes of the original: LF becomes CR LF")


if __name__ == "__main__":
    main()
