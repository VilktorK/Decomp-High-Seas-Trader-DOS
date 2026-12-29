#!/usr/bin/env python3
"""Expected output of the FM driver test: the OPL3 register writes and the call results of the original driver, run in
Unicorn.

    tests/sound/fm_driver.py <output folder>

Runs inside tools/sandbox.sh (see tools/check_tests.py). It loads original/DRIVERS/SBPRO2.MDI, the 16-bit real-mode
Miles driver, at a real-mode segment, and calls its entries the way the game's Miles library does: AX = function, BX =
the driver handle, CX, DX, SI, DI = arguments, the call pushed as a far call that the driver's handler returns from with
IRET. The OPL3 ports (0x220 to 0x223, and 0x228 and 0x229 for the detection) are the chip; the instrument file
SAMPLE.OPL is read through the DOS calls of the driver (open, read, seek, close).

Every case is a script: one command per line, run in order. The cases are the 20 files of original/MIDI (their timbres
and channel messages) and the synthetic cases below, which cover what the files do not send. The commands:

    at <tick>             the tick of the next writes and results (the writes are logged with it)
    install               the game's install: detect, start, open the timbre file, detect again
    missing               SAMPLE.OPL is not in the game folder (from here on)
    silent                the chip does not answer its status register (from here on)
    start                 0x305, the driver's start again (a second start)
    shutdown              0x306, the driver's shutdown
    open                  0x501, opens the name at 0x02A0 (the install writes SAMPLE.OPL there)
    name <hex>            the name at 0x02A0 that 0x501 opens (its bytes; no bytes: an empty name, not opened)
    detect                0x304, the chip detection
    block <hex>           0x503 with the TIMB chunk of the queue (its bytes, from "TIMB")
    queue <count> <hex>   0x502 with CX = count, the bytes of the queue (the messages, sysex and all)
    message <s> <d1> <d2> one channel message through the 0x502 of one message (no result)
    status <bank> <patch> 0x504, the heap offset of a loaded timbre
    lock <bank> <patch> <flag>  0x505, locks (flag nonzero) or unlocks a timbre (bank and patch 255: all)
    heap <offset> <count> the bytes of the timbre heap at that offset (the heap is at 0x1A14 of the driver)
    game big              the game folder of the case is the one with the synthetic SAMPLE.OPL of big_timbre_file() (the
                          heap of the driver fills there, so the timbres are evicted); it must come before install

The output of a case is the file <name>.expect, one line per item, in order:

    W <tick> <register> <value>     an OPL3 register write (register 0 to 0x1FF, bit 8 is the second bank)
    R <tick> <code> <value>         the result of a call (code 0x304 to 0x505, as a decimal number)
    H <tick> <offset> <value>       a byte of the timbre heap (its offset from 0x1A14, as the heap command gives it)

The tick is the time of the message in the XMI event list (the sum of the delay bytes, in 1/120 s); a note-on is
followed by its duration, and its note-off is an event at the end of the note. Sysex and meta events are sent to the
queue as the game sends them, so they are in the queue bytes and not in the event list. The script of a case is written
as <name>.script, in the same format, for the C test (tests/sound/fm_driver.c).
"""
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_X86, UC_HOOK_CODE, UC_HOOK_INSN, UC_HOOK_INTR, UC_MODE_16, Uc, UcError
from unicorn.x86_const import (UC_X86_INS_IN, UC_X86_INS_OUT, UC_X86_REG_AX, UC_X86_REG_BX, UC_X86_REG_CS,
                               UC_X86_REG_CX, UC_X86_REG_DI, UC_X86_REG_DS, UC_X86_REG_DX, UC_X86_REG_ES,
                               UC_X86_REG_FLAGS, UC_X86_REG_IP, UC_X86_REG_SI, UC_X86_REG_SP, UC_X86_REG_SS)

ROOT = Path(__file__).resolve().parents[2]
ORIGINAL = ROOT / "original"
DRIVER = ORIGINAL / "DRIVERS" / "SBPRO2.MDI"

SEGMENT = 0x1000                 # the driver's segment; its image starts at linear 0x10000
BASE = SEGMENT << 4
SIZE = 0x10000                   # one segment
ENTRY = 0x00E2                   # the entry point of the driver (header offset 0x34)
SENTINEL = 0x7F00                # a HLT here: the return address of every call
STACK = 0xFFF0
HANDLE = 1                       # the driver handle, stored at offset 0x32 (the BX of every call)
MESSAGES = 0x320                 # the driver's queue: MIDI bytes for function 0x502, or the TIMB block for 0x503
PAIR_NAME = 0x2A0                # the instrument file name that function 0x501 opens
FIRST_HANDLE = 5
CARRY = 1
DOS_INVALID_HANDLE = 6
TIMBRE_NAME = "SAMPLE.OPL"
NO_TIMBRES = "no-timbres"        # the game folder of the missing cases: the driver only, without SAMPLE.OPL
BIG_FOLDER = "big"               # the game folder of the eviction cases: the driver and the synthetic SAMPLE.OPL
HEAP = 0x1A14                    # the timbre heap of the driver (the heap command gives offsets from it)
# The paths of the original that a case must reach, with the least number of hits: the test of a path is only meaningful
# when the original runs it. owner_past_table counts StealVoice's writes of owner[voice] past the 21-byte table (at 0x3784,
# for voice 0xFF), partner_release the calls that release the partner of the victim (0x375E), and partner_self those that
# release the victim itself.
REACHED = {"syn_steal_self_release": {"owner_past_table": 4, "partner_release": 1, "partner_self": 1}}


class Oracle:
    """The original driver in Unicorn, with the OPL3 ports and the DOS calls it uses."""

    def __init__(self):
        self.uc = Uc(UC_ARCH_X86, UC_MODE_16)
        self.uc.mem_map(BASE, SIZE)
        self.uc.mem_write(BASE, DRIVER.read_bytes())
        self.uc.mem_write(BASE + SENTINEL, b"\xf4")             # HLT
        self.write(0x32, struct.pack("<H", HANDLE))             # the slot: the BX of every driver call
        self.tick = 0
        self.log = []                                            # ("W", tick, register, value) or ("R", tick, code, value)
        self.address = [0, 0]                                    # the address port of each bank
        self.timer1 = False                                      # timer 1 running: the status reads 0xC0
        self.handles = {}
        self.failure = None
        self.missing = False                                     # SAMPLE.OPL is not found
        self.silent = False                                      # the status register reads 0xFF
        self.timbre_bytes = None                                 # SAMPLE.OPL when it is not the original's (game big)
        self.uc.hook_add(UC_HOOK_INSN, self.guard(self.port_in), None, 1, 0, UC_X86_INS_IN)
        self.uc.hook_add(UC_HOOK_INSN, self.guard(self.port_out), None, 1, 0, UC_X86_INS_OUT)
        self.uc.hook_add(UC_HOOK_INTR, self.guard(self.interrupt))
        self.reached = {"owner_past_table": 0, "partner_release": 0, "partner_self": 0}
        self.uc.hook_add(UC_HOOK_CODE, self.guard(self.code), None, BASE + 0x3784, BASE + 0x3784)
        self.uc.hook_add(UC_HOOK_CODE, self.guard(self.code), None, BASE + 0x375E, BASE + 0x375E)

    # ---- memory and registers

    def write(self, offset, data):
        self.uc.mem_write(BASE + offset, bytes(data))

    def read(self, offset, count):
        return bytes(self.uc.mem_read(BASE + offset, count))

    def get(self, register):
        return self.uc.reg_read(register)

    def put(self, register, value):
        self.uc.reg_write(register, value & 0xFFFF)

    # ---- hooks: a hook must not raise through Unicorn, so the exception is kept and the run stops

    def guard(self, function):
        def run(uc, *arguments):
            try:
                return function(*arguments[:-1])
            except Exception as error:          # noqa: BLE001
                self.failure = error
                uc.emu_stop()
                return 0
        return run

    # The chip: bank 0 at the base port 0x220 and at 0x228 (the detection of 0x2A95 uses base + 8), bank 1 at
    # base + 2. Address ports are even, data ports the next byte.
    ADDRESS = {0x220: 0, 0x228: 0, 0x222: 1}
    DATA = {0x221: 0, 0x229: 0, 0x223: 1}

    def port_in(self, port, size):
        if port in self.ADDRESS:
            if self.silent:
                return 0xFF
            return 0xC0 if self.timer1 else 0x00                 # the status register of the chip
        raise RuntimeError(f"read of port 0x{port:X}")

    def port_out(self, port, size, value):
        if port in self.ADDRESS:
            self.address[self.ADDRESS[port]] = value & 0xFF
        elif port in self.DATA:
            bank = self.DATA[port]
            register = self.address[bank] | (bank << 8)
            self.log.append(("W", self.tick, register, value & 0xFF))
            if register == 0x004:
                if value & 0x80:
                    self.timer1 = False
                elif value & 0x01:
                    self.timer1 = True
        else:
            raise RuntimeError(f"write of port 0x{port:X}")

    def code(self, address, size):
        """Counts the hits of the paths in REACHED (see there)."""
        if address == BASE + 0x3784:
            if self.get(UC_X86_REG_DI) >= 21:               # the owner of a voice past the 21-byte table
                self.reached["owner_past_table"] += 1
        elif address == BASE + 0x375E:
            self.reached["partner_release"] += 1
            if self.get(UC_X86_REG_DI) == self.get(UC_X86_REG_SI):   # DI is the note released, SI the victim
                self.reached["partner_self"] += 1

    # ---- DOS: the driver opens, reads, seeks and closes its instrument file

    def interrupt(self, number):
        if number != 0x21:
            raise RuntimeError(f"interrupt 0x{number:X}")
        function = (self.get(UC_X86_REG_AX) >> 8) & 0xFF
        carry = 0
        if function == 0x3D:                                    # open: DS:DX is the name
            name = self.dos_string()
            if self.missing:
                data = None
            elif self.timbre_bytes is not None and name.upper() == TIMBRE_NAME:
                data = self.timbre_bytes
            else:
                path = self.find_file(name)
                data = None if path is None else path.read_bytes()
            if data is None:
                self.put(UC_X86_REG_AX, 2)
                carry = CARRY
            else:
                handle = FIRST_HANDLE + len(self.handles)
                self.handles[handle] = [data, 0]
                self.put(UC_X86_REG_AX, handle)
        elif function == 0x3F:                                  # read: CX bytes into DS:DX
            entry = self.handles.get(self.get(UC_X86_REG_BX))
            if entry is None:                                   # a closed or unknown handle: an error, no bytes
                self.put(UC_X86_REG_AX, DOS_INVALID_HANDLE)
                carry = CARRY
            else:
                data = entry[0][entry[1]:entry[1] + self.get(UC_X86_REG_CX)]
                entry[1] += len(data)
                self.uc.mem_write(self.get(UC_X86_REG_DS) * 16 + self.get(UC_X86_REG_DX), data)
                self.put(UC_X86_REG_AX, len(data))
        elif function == 0x42:                                  # seek from the start: CX:DX
            entry = self.handles.get(self.get(UC_X86_REG_BX))
            if entry is None:
                self.put(UC_X86_REG_AX, DOS_INVALID_HANDLE)
                carry = CARRY
            else:
                entry[1] = (self.get(UC_X86_REG_CX) << 16) | self.get(UC_X86_REG_DX)
                self.put(UC_X86_REG_DX, entry[1] >> 16)
                self.put(UC_X86_REG_AX, entry[1] & 0xFFFF)
        elif function == 0x3E:                                  # close
            self.handles.pop(self.get(UC_X86_REG_BX), None)
        else:
            raise RuntimeError(f"DOS function 0x{function:02X}")
        self.put(UC_X86_REG_FLAGS, (self.get(UC_X86_REG_FLAGS) & ~CARRY) | carry)

    def dos_string(self):
        address = self.get(UC_X86_REG_DS) * 16 + self.get(UC_X86_REG_DX)
        out = bytearray()
        while len(out) < 128:
            byte = self.uc.mem_read(address + len(out), 1)[0]
            if byte == 0:
                break
            out.append(byte)
        return out.decode("ascii")

    @staticmethod
    def find_file(name):
        """The file of the original folder that the DOS name gives, in any case."""
        wanted = name.replace("\\", "/").lstrip("/").upper()
        for path in ORIGINAL.rglob("*"):
            if path.is_file() and str(path.relative_to(ORIGINAL)).upper() == wanted:
                return path
        return None

    # ---- calls

    def call(self, function, cx=0, dx=0):
        """Calls the driver function the way AIL_call_driver does: a far call whose return address is SENTINEL,
        so the driver's IRET ends the run there. Returns the AX that the driver leaves."""
        for register in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_ES, UC_X86_REG_SS):
            self.put(register, SEGMENT)
        self.put(UC_X86_REG_SP, STACK)
        for value in (0x0202, SEGMENT, SENTINEL):              # the IRET frame: FLAGS, CS, IP
            self.put(UC_X86_REG_SP, self.get(UC_X86_REG_SP) - 2)
            self.uc.mem_write(BASE + self.get(UC_X86_REG_SP), struct.pack("<H", value))
        for register, value in ((UC_X86_REG_AX, function), (UC_X86_REG_BX, HANDLE), (UC_X86_REG_CX, cx),
                                (UC_X86_REG_DX, dx), (UC_X86_REG_SI, 0), (UC_X86_REG_DI, 0)):
            self.put(register, value)
        self.put(UC_X86_REG_IP, ENTRY)
        try:
            self.uc.emu_start(BASE + ENTRY, BASE + SENTINEL, count=5_000_000)
        except UcError as error:
            raise RuntimeError(f"driver function 0x{function:X} stopped: {error}") from error
        if self.failure is not None:
            raise self.failure
        if self.get(UC_X86_REG_IP) != SENTINEL:          # the instruction limit ended the run: the driver did not return
            raise RuntimeError(f"driver function 0x{function:X} did not return")
        return self.get(UC_X86_REG_AX)

    def result(self, code, value):
        self.log.append(("R", self.tick, code, value))

    def install(self):
        """The game's install (SetDriverIo and CreateMdiDriver): the defaults of the io block are copied into the image,
        the chip is detected, the driver is started (0x305), its instrument file is opened (0x501) and the chip is
        detected again (0x304). The results of these calls are not part of the case (the game's install ignores them)."""
        self.tick = 0
        self.call(0x300)
        self.write(0x16, self.read(0x520, 24))
        self.call(0x304)
        self.call(0x305)
        self.write(PAIR_NAME, TIMBRE_NAME.encode("ascii") + b"\0")
        self.call(0x501)
        self.call(0x304)

    def send(self, status, data1, data2):
        """One channel message through function 0x502 (CX = 1), at the current tick."""
        data = bytes([status, data1]) + (b"" if status & 0xF0 in (0xC0, 0xD0) else bytes([data2]))
        self.write(MESSAGES, data)
        self.call(0x502, cx=1)

    def run(self, lines):
        """Runs the commands of a script, in order."""
        for number, line in enumerate(lines, 1):
            words = line.split()
            if not words:
                continue
            try:
                self.command(words[0], words[1:])
            except (ValueError, IndexError) as error:
                raise ValueError(f"script line {number}: {line!r}: {error}") from error
            if self.failure is not None:
                raise self.failure

    def command(self, name, args):
        if name == "at":
            self.tick = int(args[0])
        elif name == "install":
            self.install()
        elif name == "missing":
            self.missing = True
        elif name == "game":
            if args[0] != BIG_FOLDER:
                raise ValueError(f"unknown game folder {args[0]!r}")
            self.timbre_bytes = big_timbre_file()
        elif name == "name":
            text = bytes.fromhex(args[0]) if args else b""
            self.write(PAIR_NAME, text + b"\0")
        elif name == "silent":
            self.silent = True
        elif name == "start":
            self.result(0x305, self.call(0x305))
        elif name == "shutdown":
            self.result(0x306, self.call(0x306))
        elif name == "open":
            self.result(0x501, self.call(0x501))
        elif name == "detect":
            self.result(0x304, self.call(0x304))
        elif name == "block":
            data = bytes.fromhex(args[0])
            self.write(MESSAGES, data)
            self.result(0x503, self.call(0x503))
        elif name == "queue":
            count = int(args[0])
            self.write(MESSAGES, bytes.fromhex(args[1]))
            self.result(0x502, self.call(0x502, cx=count))
        elif name == "message":
            status, data1, data2 = (int(word) for word in args)
            self.send(status, data1, data2)
        elif name == "status":
            bank, patch = int(args[0]), int(args[1])
            self.result(0x504, self.call(0x504, cx=(bank << 8) | patch))
        elif name == "lock":
            bank, patch, flag = int(args[0]), int(args[1]), int(args[2])
            self.result(0x505, self.call(0x505, cx=(bank << 8) | patch, dx=flag))
        elif name == "heap":
            offset, count = int(args[0]), int(args[1])
            for position in range(offset, offset + count):
                self.log.append(("H", self.tick, position, self.read(HEAP + position, 1)[0]))
        else:
            raise ValueError(f"unknown command {name!r}")


def chunks(data, start, end):
    """The IFF chunks in data[start:end], as (identifier, body start, body end)."""
    out = []
    position = start
    while position + 8 <= end:
        identifier = data[position:position + 4].decode("latin-1")
        size = struct.unpack_from(">I", data, position + 4)[0]
        body = position + 8
        out.append((identifier, body, min(body + size, end)))
        position = body + size + (size & 1)
    return out


def find_sequence(data):
    """The TIMB and EVNT chunks of the first XMIDI sequence: a FORM XMID, or the first one of a CAT of them."""
    def walk(start, end):
        for identifier, body, stop in chunks(data, start, end):
            if identifier == "FORM" and data[body:body + 4] == b"XMID":
                return {name: (b, e) for name, b, e in chunks(data, body + 4, stop) if name in ("TIMB", "EVNT")}
            if identifier == "CAT ":
                found = walk(body + 4, stop)
                if found is not None:
                    return found
        return None

    found = walk(0, len(data))
    if found is None or "EVNT" not in found:
        raise ValueError("no XMIDI sequence with an EVNT chunk")
    return found


def variable_length(data, position):
    """A MIDI variable-length value: 7 bits a byte, the high bit set on every byte but the last."""
    value = 0
    while True:
        byte = data[position]
        position += 1
        value = (value << 7) | (byte & 0x7F)
        if not byte & 0x80:
            return value, position


def parse_events(data, body, end):
    """The channel messages of an EVNT chunk as (tick, status, data1, data2), in time order. Delay bytes below
    0x80 add to the time. A note-on is followed by its duration, and its note-off is a message at the end."""
    events = []
    position = body
    tick = 0
    while position < end:
        delay = 0
        while position < end and data[position] < 0x80:
            delay += data[position]
            position += 1
        tick += delay
        if position >= end:
            break
        status = data[position]
        position += 1
        if status == 0xFF:
            kind, length = data[position], data[position + 1]
            position += 2
            if kind == 0x2F:
                break
            position += length
        elif status in (0xF0, 0xF7):
            length, position = variable_length(data, position)
            position += length
        elif status & 0xF0 == 0x90:
            note, velocity = data[position], data[position + 1]
            duration, position = variable_length(data, position + 2)
            events.append((tick, status, note, velocity, 0))
            events.append((tick + duration, 0x80 | status & 0x0F, note, 0x40, 1))
        elif status & 0xF0 in (0xC0, 0xD0):
            events.append((tick, status, data[position], 0, 0))
            position += 1
        elif status & 0xF0 in (0x80, 0xA0, 0xB0, 0xE0):
            events.append((tick, status, data[position], data[position + 1], 0))
            position += 2
        else:
            raise ValueError(f"unknown event status 0x{status:02X} at byte {position - 1}")
    # A stable sort by time keeps each note-off after its note-on, which comes first in the list.
    events.sort(key=lambda event: event[0])
    return [event[:4] for event in events]


def midi_script(data):
    """The script of one XMI file: install, the TIMB chunk as the game queues it (its header and body), then one queue
    of one message for each channel message, at its tick."""
    sequence = find_sequence(data)
    lines = ["install"]
    if "TIMB" in sequence:
        body, end = sequence["TIMB"]
        lines.append("block " + data[body - 8:end].hex())
    body, end = sequence["EVNT"]
    for tick, status, data1, data2 in parse_events(data, body, end):
        message = bytes([status, data1]) + (b"" if status & 0xF0 in (0xC0, 0xD0) else bytes([data2]))
        lines.append(f"at {tick}")
        lines.append(f"queue 1 {message.hex()}")
    return lines


# ---- synthetic cases: what the files do not send

def timb(pairs):
    """The TIMB chunk of (bank, patch) pairs, as the game queues it."""
    body = struct.pack("<H", len(pairs)) + b"".join(bytes([patch, bank]) for bank, patch in pairs)
    return "block " + (b"TIMB" + struct.pack(">I", len(body)) + body).hex()


class Builder:
    """A script under construction: each event is at a tick of its own, so the writes of a case differ in tick."""

    def __init__(self):
        self.lines = []
        self.now = 0

    def add(self, line):
        self.lines.append(line)

    def at(self, tick=None):
        self.now = self.now + 1 if tick is None else tick
        self.lines.append(f"at {self.now}")

    def msg(self, status, data1=0, data2=0):
        """One channel message through the queue, at a tick of its own."""
        self.at()
        data = [status, data1] if status & 0xF0 in (0xC0, 0xD0) else [status, data1, data2]
        self.lines.append(f"queue 1 {bytes(data).hex()}")

    def note_on(self, channel, key, velocity):
        self.msg(0x90 | channel, key, velocity)

    def note_off(self, channel, key):
        self.msg(0x80 | channel, key, 0x40)

    def control(self, channel, controller, value):
        self.msg(0xB0 | channel, controller, value)

    def program(self, channel, patch):
        self.msg(0xC0 | channel, patch)

    def bend(self, channel, low, high):
        self.msg(0xE0 | channel, low, high)

    def queue(self, count, data):
        self.at()
        self.lines.append(f"queue {count} {bytes(data).hex()}")

    def text(self):
        return self.lines


def name_line(text):
    """The name command: the name that 0x501 opens, as its bytes (empty: no name)."""
    return ("name " + text.encode("ascii").hex()).rstrip()


def prelude(b, pairs=((0, 0), (0, 1), (0, 2), (0, 3), (0, 9), (0, 10), (127, 31))):
    """The install, and the timbres of most of the cases."""
    b.add("install")
    b.add(timb(list(pairs)))


def case_bend_plain():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    for low, high in ((0x00, 0x40), (0x7F, 0x7F), (0x00, 0x00), (0x40, 0x40), (0x01, 0x3F)):
        b.bend(0, low, high)
    b.note_off(0, 60)
    return b.text()


def case_bend_data_entry():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.program(1, 1)
    b.note_on(0, 60, 100)
    b.note_on(1, 64, 90)
    for value in (2, 12, 127, 0):
        b.control(0, 6, value)
        for low, high in ((0x00, 0x00), (0x7F, 0x7F), (0x00, 0x40), (0x40, 0x60)):
            b.bend(0, low, high)
    b.control(1, 6, 24)
    b.bend(1, 0x7F, 0x7F)
    b.bend(1, 0x00, 0x00)
    b.note_off(0, 60)
    b.note_off(1, 64)
    return b.text()


def case_bend_extreme():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 0x7F, 127)
    b.note_on(0, 0xFF, 0x7F)
    b.note_on(0, 0x00, 1)
    b.control(0, 6, 0xFF)
    for low, high in ((0xFF, 0xFF), (0x7F, 0x7F), (0x00, 0x00), (0xFF, 0x00)):
        b.bend(0, low, high)
    b.control(0, 6, 0x80)
    b.bend(0, 0x80, 0x80)
    for key in (0x7F, 0xFF, 0x00):
        b.note_off(0, key)
    return b.text()


def case_sustain_hold():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.control(0, 64, 0x7F)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)                    # held by the pedal
    b.note_on(0, 60, 100)                # a new note of the same key
    b.note_off(0, 60)                    # held too
    b.note_on(0, 62, 100)
    b.note_off(0, 62)
    b.control(0, 64, 0x00)               # the pedal goes up: the held notes end
    b.note_on(0, 64, 100)
    b.control(0, 64, 0x3F)
    b.note_off(0, 64)
    return b.text()


def case_sustain_signed():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    b.control(0, 64, 0x7F)
    b.note_off(0, 60)                    # held
    b.control(0, 64, 0x80)               # a signed byte below 0x40: the pedal is up, the note ends
    b.note_on(0, 62, 100)
    b.note_off(0, 62)                    # 0x80 is not a hold
    b.note_on(0, 64, 100)
    b.control(0, 64, 0xC0)
    b.note_off(0, 64)
    b.control(0, 64, 0x40)               # 0x40 holds
    b.note_on(0, 65, 100)
    b.note_off(0, 65)
    b.control(0, 64, 0x3F)               # 0x3F releases
    return b.text()


def case_reset_controllers():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.control(0, 64, 0x7F)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)                    # held
    b.control(0, 11, 0x20)
    b.control(0, 1, 0x60)
    b.control(0, 121, 0)                 # reset all controllers: the held note ends, expression 0x7F again
    b.note_on(0, 62, 100)
    b.bend(0, 0x00, 0x00)
    b.note_off(0, 62)
    return b.text()


def case_modulation():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    for value in (0x3F, 0x40, 0x7F, 0x80, 0xC0, 0xFF, 0x00, 0x41):
        b.control(0, 1, value)
    b.note_off(0, 60)
    return b.text()


def case_volume_expression():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 127)
    for value in (0x7F, 0x40, 0x01, 0x00, 0x80, 0xFF):
        b.control(0, 7, value)
    for value in (0x7F, 0x20, 0x80, 0xFF, 0x00):
        b.control(0, 11, value)
    for velocity in (1, 0x7F, 0x80, 0xFF):
        b.note_on(0, 64, velocity)
        b.note_off(0, 64)
    b.control(0, 7, 0xFF)
    b.control(0, 11, 0xFF)               # 255 * 255 doubles past 16 bits
    b.note_on(0, 65, 0x7F)
    b.note_off(0, 65)
    b.control(0, 11, 0x81)               # 255 * 129 * 2 = 65790: the high byte is 1, the zero test sees 0
    b.note_on(0, 66, 0x7F)
    b.note_off(0, 66)
    return b.text()


def case_pan():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    for value in (0x00, 0x1B, 0x1C, 0x40, 0x63, 0x64, 0x7F, 0x80, 0xFF):
        b.control(0, 10, value)
    b.note_off(0, 60)
    return b.text()


def case_bank_next_lock():
    b = Builder()
    prelude(b)
    b.program(0, 1)
    b.control(0, 114, 127)               # the next program change takes bank 127
    b.program(0, 31)
    b.note_on(0, 60, 100)
    b.control(0, 112, 0x40)              # the channel's bank (its steal priority)
    for value in (0x7F, 0x40, 0x80, 0x3F):
        b.control(0, 113, value)         # protect the channel's timbre; 0x80 is a signed byte below 0x40
    b.note_off(0, 60)
    b.control(0, 114, 0)
    b.program(0, 2)
    b.note_on(0, 61, 100)
    b.note_off(0, 61)
    return b.text()


def case_unknown_controllers():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    for controller in (0x10, 0x20, 0x50, 0x74, 0x75, 0x7C, 0x7E, 0x06, 0x26, 0x65):
        b.control(0, controller, 0x40)
    b.note_off(0, 60)
    return b.text()


def case_all_notes_off():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.program(1, 1)
    b.control(1, 64, 0x7F)               # the pedal on channel 1
    b.note_on(0, 60, 100)
    b.note_on(0, 62, 100)
    b.note_on(0, 64, 100)
    b.note_on(1, 65, 100)
    b.control(0, 123, 0)                 # all notes off of channel 0
    b.control(1, 123, 0)                 # held by the pedal
    b.control(1, 64, 0x00)               # the pedal up: channel 1's note ends
    return b.text()


def case_velocity_zero():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 0)                  # no note: nothing
    b.note_on(0, 60, 100)
    b.note_on(0, 60, 0)                  # a note-on of velocity 0 is a note-off
    b.note_on(0, 62, 1)
    b.note_on(0, 62, 0)
    b.note_on(0, 64, 0x7F)
    b.note_on(0, 64, 0)
    b.note_on(0, 65, 0x80)               # not a MIDI velocity: the level from the table's second half
    b.note_on(0, 65, 0xFF)
    b.note_on(0, 65, 0)
    return b.text()


def case_block_multi():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0), (0, 1), (0, 2), (127, 31), (0, 3)]))
    b.program(0, 0)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    b.program(0, 1)
    b.note_on(0, 61, 100)
    b.note_off(0, 61)
    b.program(0, 2)
    b.program(1, 3)
    b.note_on(0, 62, 100)
    b.note_on(1, 63, 100)
    b.note_off(0, 62)
    b.note_off(1, 63)
    b.program(9, 0)
    b.note_on(9, 31, 100)                # the drum bank: key 31 is the timbre (127, 31) of the block
    b.note_off(9, 31)
    b.note_on(9, 33, 100)                # (127, 33) is not in the block: no timbre, no writes
    b.note_off(9, 33)
    return b.text()


def case_block_missing_pair():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0), (0, 9), (1, 5), (0, 10)]))      # (1, 5) is not in the file: the block stops there
    b.program(0, 10)
    b.note_on(0, 60, 100)                # (0, 10) is not loaded: no timbre
    b.note_off(0, 60)
    b.add(timb([(0, 10)]))               # now it loads, and binds the channel that asked for it
    b.note_on(0, 61, 100)
    b.note_off(0, 61)
    return b.text()


def case_block_loaded_skip():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0), (0, 1)]))
    b.add(timb([(0, 0), (0, 1), (0, 2)]))
    b.add(timb([(0, 0)]))
    b.program(0, 2)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    return b.text()


def case_second_start():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.control(0, 7, 0x20)
    b.note_on(0, 60, 100)
    b.at(900)
    b.add("start")                       # 0x305 again: the heap empties, the controllers stay
    b.note_on(0, 62, 100)                # the timbres are not loaded any more: no writes
    b.note_off(0, 62)
    b.program(0, 0)
    b.add(timb([(0, 0)]))
    b.note_on(0, 64, 100)                # the volume of 0x20 is still set
    b.note_off(0, 64)
    return b.text()


def case_shutdown_messages():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.note_on(0, 60, 100)
    b.at(900)
    b.add("shutdown")
    b.note_off(0, 60)                    # the messages go on after the shutdown
    b.note_on(0, 62, 100)
    b.control(0, 7, 0x40)
    b.note_off(0, 62)
    return b.text()


def case_shutdown_block():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0)]))
    b.add("shutdown")
    b.add(timb([(0, 0)]))                # loaded already: 1, the closed file is not needed
    b.add("open")
    b.add(timb([(0, 1)]))                # the file is open again
    b.program(0, 1)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    return b.text()


def case_shutdown_stale():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0)]))
    b.add("start")                       # the timbres are unloaded; the file stays open
    b.add("shutdown")                    # now the file is closed
    b.add(timb([(0, 0)]))                # not loaded, and the file is closed: 0
    return b.text()


def case_missing_file():
    b = Builder()
    b.add("missing")
    b.add("install")
    b.add(timb([(0, 0)]))                # no SAMPLE.OPL: 0
    b.add("detect")
    b.add("open")
    b.add(timb([(0, 0)]))
    b.add("start")
    b.program(0, 0)
    b.note_on(0, 60, 100)                # no timbre: no writes
    b.note_off(0, 60)
    return b.text()


def case_silent_chip():
    b = Builder()
    b.add("silent")
    b.add("install")
    b.add("detect")                      # the chip does not answer: 0
    b.add(timb([(0, 0)]))
    b.program(0, 0)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    b.add("detect")
    return b.text()


def case_queue_mixed():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.queue(9, bytes([0xC0, 0x00,
                      0x90, 0x3C, 0x64,
                      0xF0, 0x03, 0x41, 0x42, 0x43,
                      0xF1, 0x55, 0x66,
                      0xF8, 0x11, 0x22,
                      0xD0, 0x40,
                      0xA0, 0x3C, 0x20,
                      0xB0, 0x07, 0x60,
                      0x80, 0x3C, 0x40]))
    b.queue(1, bytes([0x90, 0x40, 0x64, 0x90, 0x41, 0x64]))     # the count stops at one: the second is not sent
    return b.text()


def case_queue_vlq_sysex():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    body = bytes([0x55]) * 256
    b.queue(2, bytes([0xF0, 0x82, 0x00]) + body + bytes([0x90, 0x3C, 0x64]))     # VLQ 0x82 0x00 is 256 bytes
    b.queue(3, bytes([0xF0, 0x02, 0x11, 0x22, 0x90, 0x3E, 0x64, 0xF7, 0x00, 0x80, 0x3E, 0x40]))
    return b.text()


def case_queue_no_running_status():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.queue(3, bytes([0x90, 0x3C, 0x64,          # a note-on
                      0x3E, 0x50, 0x40,          # no status: 0x3E is a status with two data bytes, and nothing sounds
                      0x90, 0x40, 0x7F]))        # a note-on again
    b.queue(2, bytes([0x90, 0x41, 0x64, 0x41, 0x40, 0x41]))   # 0x41 read as a status: its two data bytes, then the count is done
    return b.text()


def case_queue_count():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.queue(2, bytes([0x90, 0x3C, 0x64, 0x90, 0x3E, 0x64, 0x90, 0x40, 0x64]))
    b.queue(0, bytes([0x90, 0x41, 0x64]))        # count 0: nothing is read
    return b.text()


def case_timbre_status_lock():
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0), (0, 1)]))
    b.add("status 0 0")                  # the first at the heap's start: 1
    b.add("status 0 1")                  # after the 25-byte record: 26
    b.add("status 0 2")                  # not loaded: 0
    b.add("lock 0 0 1")
    b.add("lock 0 1 0")
    b.add("lock 255 255 1")              # every slot
    b.add("lock 255 255 0")
    b.add("status 0 0")
    return b.text()


def case_program_then_load():
    b = Builder()
    prelude(b, pairs=((0, 0),))
    b.program(0, 5)                      # (0, 5) is not loaded: the channel has no timbre
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    b.add(timb([(0, 5)]))                # the load binds the channel that asked for patch 5
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    return b.text()


def case_banks_two_channels():
    b = Builder()
    prelude(b)
    b.program(0, 1)
    b.control(1, 114, 127)
    b.program(1, 31)                     # bank 127, patch 31 on channel 1
    b.note_on(0, 60, 100)
    b.note_on(1, 60, 100)
    b.control(1, 112, 0x40)
    b.note_off(0, 60)
    b.note_off(1, 60)
    return b.text()


def case_steal_bank():
    b = Builder()
    prelude(b)
    b.control(0, 112, 0x40)              # channel 0 has a bank of 0x40 or more: its notes steal last
    b.program(0, 0)
    b.program(1, 0)
    for key in range(48, 53):
        b.note_on(0, key, 100)
    for key in range(60, 67):
        b.note_on(1, key, 100)           # 24 voices wanted of 18: notes are stolen
    for key in range(53, 56):
        b.note_on(0, key, 100)
    for key in (48, 60, 53):
        b.note_off(0 if key != 60 else 1, key)
    return b.text()


def case_steal_signed_bank():
    """The bank of a channel is compared as a signed byte (jge at 0x36B4). Channel 0 has bank 0x80, which is negative, so
    its notes keep the priority key and are stolen first; with a bank of 0x40 they would steal last (case_steal_bank).
    Channel 1 keeps bank 0, which is the priority key in both cases."""
    b = Builder()
    prelude(b)
    b.control(0, 112, 0x80)
    b.program(0, 0)
    b.program(1, 0)
    for key in range(48, 53):
        b.note_on(0, key, 100)
    for key in range(60, 67):
        b.note_on(1, key, 100)
    for key in range(53, 56):
        b.note_on(0, key, 100)
    for key in (48, 60, 53):
        b.note_off(0 if key != 60 else 1, key)
    return b.text()


def case_open_name():
    """0x501 opens the name at 0x02A0 that the caller wrote. An empty name is not opened, and neither is a name the game
    folder does not have: the handle is -1, and 0x503 for a timbre then returns 0 (its result is 1 once none is left)."""
    b = Builder()
    b.add("install")
    b.add(name_line(""))
    b.add("open")                        # 1: the name is empty, the handle is -1
    b.add(timb([(0, 0)]))                # 0: no file
    b.add(name_line("SAMPLE.OPL"))
    b.add("open")                        # 1
    b.add(timb([(0, 0)]))                # 1: the timbre is loaded
    b.add(name_line("NO-SUCH.OPL"))
    b.add("open")                        # 1: the file is not in the game folder
    b.add(timb([(0, 1)]))                # 0: no file
    b.add(name_line("SAMPLE.OPL"))
    b.add("open")
    b.add(timb([(0, 1)]))                # 1
    b.add("status 0 1")                  # the heap offset of the timbre plus one
    return b.text()


def case_keys_high():
    b = Builder()
    prelude(b)
    b.program(0, 1)
    b.program(1, 0)
    for key in (0x80, 0xC0, 0xFE, 0xFF, 0x7F):
        b.note_on(0, key, 100)
    for key in (0xFF, 0x90):
        b.note_on(1, key, 100)
    for key in (0x80, 0xC0, 0xFE, 0xFF, 0x7F):
        b.note_off(0, key)
    for key in (0xFF, 0x90):
        b.note_off(1, key)
    return b.text()


def case_message_api():
    b = Builder()
    prelude(b)
    b.add("at 1")
    b.add("message 192 0 85")            # 0xC0, program 0; its second data byte is not sent
    b.add("at 2")
    b.add("message 144 60 100")
    b.add("at 3")
    b.add("message 144 60 0")            # velocity 0: a note-off
    b.add("at 4")
    b.add("message 176 7 64")
    b.add("at 5")
    b.add("message 224 0 96")            # a bend
    b.add("at 6")
    b.add("message 208 32 48")           # channel pressure: no second byte
    b.add("at 7")
    b.add("message 160 60 32")           # aftertouch: nothing
    b.add("at 8")
    b.add("message 144 62 90")
    b.add("at 9")
    b.add("message 128 62 64")
    return b.text()


def case_pitch_bend_sustain():
    b = Builder()
    prelude(b)
    b.program(0, 0)
    b.control(0, 6, 12)
    b.control(0, 64, 0x7F)
    b.note_on(0, 60, 100)
    b.bend(0, 0x7F, 0x7F)
    b.note_off(0, 60)                    # held: the pitch of the held note still follows the bend
    b.bend(0, 0x00, 0x00)
    b.control(0, 64, 0x00)
    return b.text()


def original_record(data, bank, patch):
    """The record of bank and patch in a SAMPLE.OPL file (its directory, then the record at its offset)."""
    position = 0
    while data[position + 1] != 0xFF:
        if data[position] == patch and data[position + 1] == bank:
            low, high = struct.unpack_from("<HH", data, position + 2)
            offset = low | high << 16
            size = struct.unpack_from("<H", data, offset)[0]
            return data[offset:offset + size]
        position += 6
    raise ValueError(f"no timbre {bank} {patch} in the original")


def big_timbre_file():
    """SAMPLE.OPL of the eviction cases: the record of (bank 0, patch 1) of the original (14 bytes), and patches 20 to 32
    of bank 0 with 600-byte records (the first word is the size). The heap of the driver is 4096 bytes: six of the big
    records and the small one fill most of it, so the next loads evict. The directory is the same kind as the original's,
    ended by a bank of 0xFF."""
    original = (ORIGINAL / TIMBRE_NAME).read_bytes()
    records = [(0, 1, original_record(original, 0, 1))]
    records += [(0, patch, struct.pack("<H", 600) + bytes(598)) for patch in range(20, 33)]
    records += [(0, 39, struct.pack("<H", 600) + bytes([0xA5]) * 598),       # the read before the last one
                (0, 40, struct.pack("<H", 25) + bytes(range(1, 19)))]        # the last record: 25 claimed, 20 in the file
    directory_size = (len(records) + 1) * 6
    directory = b""
    body = b""
    for bank, patch, record in records:
        offset = directory_size + len(body)
        directory += struct.pack("<BBHH", patch, bank, offset & 0xFFFF, offset >> 16)
        body += record
    return directory + struct.pack("<BBHH", 0, 0xFF, 0, 0) + body


def case_record_truncated():
    """The last record of the file is cut short: its size says 25 bytes and the file has 20. The read leaves the last 5 bytes
    of the record buffer as the previous read put them (0xA5 of patch 39), which are the second operator's bytes of a note."""
    b = Builder()
    b.add("game big")
    b.add("install")
    b.add(timb([(0, 39)]))
    b.add(timb([(0, 40)]))
    b.program(0, 40)
    b.note_on(0, 60, 100)
    b.note_off(0, 60)
    return b.text()


def case_evict_lru():
    """Six 600-byte timbres, then the small one, which sounds (a note-on takes the stamp of the newest use). Then loads
    of more big ones evict the least recent unprotected timbre each time: patch 20, then 22 (21 is protected), and the
    small one when its stamp comes up. Its note ends with it, and its channel loses the timbre."""
    b = Builder()
    b.add("game big")
    b.add("install")
    b.add(timb([(0, p) for p in range(20, 26)]))   # 3600 bytes
    b.add("lock 0 21 1")                # patch 21 is protected
    b.add(timb([(0, 1)]))               # the small record: 3614 bytes
    b.program(0, 1)
    b.note_on(0, 60, 100)               # it sounds
    for patch in range(26, 33):
        b.add(timb([(0, patch)]))       # each load evicts when the heap is full
    b.add("status 0 1")
    b.add("status 0 20")
    b.add("status 0 21")
    b.add("status 0 26")
    b.note_on(0, 62, 100)               # channel 0 lost its timbre with patch 1: no writes
    b.note_off(0, 62)
    return b.text()


def case_evict_channel_lock():
    b = Builder()
    b.add("game big")
    b.add("install")
    b.add(timb([(0, 1)]))
    b.program(0, 1)
    b.control(0, 113, 0x7F)              # the channel's timbre is protected
    b.control(0, 113, 0x80)              # 0x80 is a signed byte below 0x40: the protection goes
    b.add(timb([(0, p) for p in range(20, 26)]))
    b.add(timb([(0, 26)]))               # evicts patch 1, now unprotected, which is the least recent
    b.add("status 0 1")
    b.add("status 0 20")
    b.add("status 0 26")
    b.note_on(0, 60, 100)                # the channel's timbre went with patch 1: no writes
    b.note_off(0, 60)
    return b.text()


def case_steal_self_release():
    """StealVoice's partner self-release (0x3739..0x3766), and the passes after it. Channel 2 has a four-operator note (the
    25-byte record of patch 0) and no free percussion pair, so it steals. The victim is the four-operator voiced note of the
    smallest key: note 3, a two-operator note on voice 0 (channel 0). The partner of a victim is read from table 0x0C6A by
    its note index, and for note 3 that is voice 0, the victim's own: the partner release frees the victim, the target gets
    voice 0xFF, and its owner is written past the owner table (owner[0xFF] and owner[0x102], the heap bytes 0xC5 and 0xC8).
    The other passes of the same call keep the victim of the first (word [bp-8]) and write the same bytes again.

    The setup: notes 0 to 2 take voices 0 to 2 (channel 1, bank 0x40 so its key is the largest of the voiced ones), voice 0
    is freed, and note 0 takes voice 3. Notes 3 to 16 take voices 4 to 17, and note 3 (voice 4) is released: the victim takes
    it, and voice 0 from the round robin, which wraps there. Voices 9 to 11 are then released and voices 1 and 2 too, so the
    victim is the only four-operator voiced note. The timbre of patch 13 is at heap offset 193, so its bytes 4 and 7 are the
    heap bytes 0xC5 and 0xC8: a note on it after the steal reads what the owner writes put there.
    """
    b = Builder()
    b.add("install")
    b.add(timb([(0, 0)] + [(0, patch) for patch in range(1, 14)]))
    b.control(1, 112, 0x40)
    b.control(2, 112, 0x40)
    b.program(0, 1)
    b.program(1, 2)
    b.program(2, 0)
    b.note_on(1, 60, 100)                # note 0, voice 0
    b.note_on(1, 62, 100)                # note 1, voice 1
    b.note_on(1, 64, 100)                # note 2, voice 2
    b.note_off(1, 60)                    # voice 0 and note 0 are free
    b.note_on(1, 65, 100)                # note 0, voice 3
    for key in range(66, 80):            # notes 3 to 16, voices 4 to 17
        b.note_on(1, key, 100)
    b.note_off(1, 66)                    # note 3 and voice 4 are free
    b.note_on(0, 60, 100)                # the victim: note 3, voice 0
    b.note_on(1, 90, 100)                # note 17, voice 4
    for key in (71, 72, 73):             # voices 9, 10 and 11: no four-operator note is left but the victim
        b.note_off(1, key)
    b.note_off(1, 62)
    b.note_off(1, 64)
    b.note_on(2, 70, 100)                # the target: note 1, four operators, steals
    b.add("heap 193 8")                  # patch 13's record: the bytes 0xC5 and 0xC8 are its bytes 4 and 7
    b.program(3, 13)
    b.note_on(3, 60, 100)                # reads the bytes the owner writes put there
    b.note_off(3, 60)
    return b.text()


SYNTHETIC = {
    "syn_steal_self_release": case_steal_self_release,
    "syn_record_truncated": case_record_truncated,
    "syn_evict_lru": case_evict_lru,
    "syn_evict_channel_lock": case_evict_channel_lock,
    "syn_bend_plain": case_bend_plain,
    "syn_bend_data_entry": case_bend_data_entry,
    "syn_bend_extreme": case_bend_extreme,
    "syn_sustain_hold": case_sustain_hold,
    "syn_sustain_signed": case_sustain_signed,
    "syn_reset_controllers": case_reset_controllers,
    "syn_modulation": case_modulation,
    "syn_volume_expression": case_volume_expression,
    "syn_pan": case_pan,
    "syn_bank_next_lock": case_bank_next_lock,
    "syn_unknown_controllers": case_unknown_controllers,
    "syn_all_notes_off": case_all_notes_off,
    "syn_velocity_zero": case_velocity_zero,
    "syn_block_multi": case_block_multi,
    "syn_block_missing_pair": case_block_missing_pair,
    "syn_block_loaded_skip": case_block_loaded_skip,
    "syn_second_start": case_second_start,
    "syn_shutdown_messages": case_shutdown_messages,
    "syn_shutdown_block": case_shutdown_block,
    "syn_shutdown_stale": case_shutdown_stale,
    "syn_missing_file": case_missing_file,
    "syn_silent_chip": case_silent_chip,
    "syn_queue_mixed": case_queue_mixed,
    "syn_queue_vlq_sysex": case_queue_vlq_sysex,
    "syn_queue_no_running_status": case_queue_no_running_status,
    "syn_queue_count": case_queue_count,
    "syn_timbre_status_lock": case_timbre_status_lock,
    "syn_program_then_load": case_program_then_load,
    "syn_banks_two_channels": case_banks_two_channels,
    "syn_steal_bank": case_steal_bank,
    "syn_steal_signed_bank": case_steal_signed_bank,
    "syn_open_name": case_open_name,
    "syn_keys_high": case_keys_high,
    "syn_message_api": case_message_api,
    "syn_pitch_bend_sustain": case_pitch_bend_sustain,
}


def write_cases(folder):
    names = []
    (folder / NO_TIMBRES / "DRIVERS").mkdir(parents=True, exist_ok=True)
    (folder / NO_TIMBRES / "DRIVERS" / "SBPRO2.MDI").write_bytes(DRIVER.read_bytes())
    (folder / BIG_FOLDER / "DRIVERS").mkdir(parents=True, exist_ok=True)
    (folder / BIG_FOLDER / "DRIVERS" / "SBPRO2.MDI").write_bytes(DRIVER.read_bytes())
    (folder / BIG_FOLDER / TIMBRE_NAME).write_bytes(big_timbre_file())
    scripts = []
    for path in sorted((ORIGINAL / "MIDI").glob("*.XMI")):
        scripts.append((path.stem, midi_script(path.read_bytes())))
    for name, make in SYNTHETIC.items():
        scripts.append((name, make()))
    for name, lines in scripts:
        names.append(name)
        (folder / f"{name}.script").write_text("\n".join(lines) + "\n")
        oracle = Oracle()
        oracle.run(lines)
        if oracle.failure is not None:
            raise oracle.failure
        for path, least in REACHED.get(name, {}).items():
            if oracle.reached[path] < least:
                raise RuntimeError(f"{name}: the original hit {path} {oracle.reached[path]} times, expected {least}")
        text = "".join(f"{kind} {t} {r} {v}\n" for kind, t, r, v in oracle.log)
        (folder / f"{name}.expect").write_text(text)
    (folder / "cases.txt").write_text("".join(f"{name}\n" for name in names))
    return names


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    folder = Path(sys.argv[1])
    folder.mkdir(parents=True, exist_ok=True)
    names = write_cases(folder)
    print(f"{len(names)} cases written to {folder}")


if __name__ == "__main__":
    try:
        main()
    except UcError as error:
        sys.exit(f"emulator error: {error}")
