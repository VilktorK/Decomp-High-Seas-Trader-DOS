"""The original HST.EXE in Unicorn, with just enough DOS, DPMI, VGA, keyboard and mouse.

Time is virtual and never depends on the speed of the host. It advances only here:
  delay(n)                      n milliseconds
  keyboard poll, mouse state    1 millisecond
  clock or date read            1 millisecond
  read of the VGA status port   0.1 millisecond
  a paced loop                  the time of one pass (waits.csv, docs/timing.md)
The game runs without sound: the sound.cfg that it reads names no driver. With SOUND it finds a Sound Blaster Pro, and
sound.py is that card.
"""
import collections
import re
import struct
import sys
import threading
import time
import zlib
from pathlib import Path

from unicorn import (UC_ARCH_X86, UC_HOOK_CODE, UC_HOOK_INSN, UC_HOOK_INTR, UC_HOOK_MEM_UNMAPPED, UC_HOOK_MEM_WRITE_PROT,
                     UC_MEM_READ_UNMAPPED, UC_MODE_32, UC_PROT_ALL, UC_PROT_READ, Uc, UcError)
from unicorn.x86_const import *

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/mapping"))
from image import Image                                 # noqa: E402
import sound as card                                    # noqa: E402

LOAD = 0x400000                 # the objects stand this far above their LE addresses: VGA memory keeps 0xA0000
HEAP, HEAP_SIZE = 0x1000000, 0x1000000
PSP, ENV, GDT = 0x8000, 0x8200, 0x1000
VGA = 0xA0000
RAND_SEED = 0x97A7C
FRAME_US, RETRACE_US = 14286, 1200
TIMER_VECTOR = 0x1C
FLUSH_US = 10 * 1000000         # with sound: drop Unicorn's translated code this often
UNPACED_SECONDS = 0.0005        # host CPU time that hints at more than a few ms of the original's computer
IN_COMBAT = 0x97362             # g_inCombat: a paced loop has one time for the sea and one for combat
BAD_HANDLE = 6
GAME_CODE = range(LOAD + 0x10000, LOAD + 0x834CD)


def tick_us(n):
    """When tick N of the 18.2 Hz timer comes: the PIT's 1193182 Hz divided by 65536."""
    return n * 65536000000 // 1193182
SOUND_CFG = bytes([0x0F, 1, 4, 1, ord("C")])            # driver 15 matches no case: no sound
DELAY = 0x71530
CALLBACK_END = 0x85000                                  # behind the code object: a callback returns here
BIOS_TICK = 0x85100                                     # the BIOS's INT 08h: it calls INT 1Ch and returns
CODE_SELECTOR, DATA_SELECTOR, PSP_SELECTOR, ENV_SELECTOR = 0x08, 0x10, 0x18, 0x20
REG32 = dict(eax=UC_X86_REG_EAX, ebx=UC_X86_REG_EBX, ecx=UC_X86_REG_ECX, edx=UC_X86_REG_EDX, esi=UC_X86_REG_ESI,
             edi=UC_X86_REG_EDI, ebp=UC_X86_REG_EBP, esp=UC_X86_REG_ESP, eip=UC_X86_REG_EIP)


class Stop(Exception):
    pass


def descriptor(base, limit, access, flags=0x4):
    if limit > 0xFFFFF:
        limit, flags = limit >> 12, flags | 0x8
    return struct.pack("<HHBBBB", limit & 0xFFFF, base & 0xFFFF, (base >> 16) & 0xFF, access,
                       (limit >> 16) | flags << 4, (base >> 24) & 0xFF)


class Machine:
    def __init__(self, replay, game_dir, output, arguments=(), waits=(), pictures=(), sound=False):
        self.image = Image(game_dir / "HST.EXE")
        self.game_dir, self.output, self.replay = game_dir, output, replay
        self.wanted = set(pictures)
        self.us, self.frame = 0, 0
        self.ticks, self.in_tick, self.flushed = 0, False, 0
        self.unpaced = None
        self.events, self.next_event = replay.events, 0
        self.keys = collections.deque()
        self.mouse_x, self.mouse_y, self.buttons = 160, 100, 0
        self.mouse_handler = None           # (event mask, selector, offset) of int 33h function 0Ch
        self.lines, self.last_picture = [], None
        self.files, self.handles = {}, {0: None, 1: None, 2: None}
        self.console = bytearray()
        self.palette, self.palette_at = bytearray(768), 0
        self.vectors, self.selectors, self.heap = {}, {}, HEAP
        self.next_selector = 0x48 if sound else 0x28            # behind 0x40, the BIOS data
        self.saved = [(int(r["address"], 16), int(r["size"])) for r in self.rows("data/map/globals.csv") if r["saved"] == "1"]
        self.reached, self.paces = [], {}
        self.state_at = None
        self.trace = collections.deque(maxlen=20)
        self.failure = None
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        self.sound = card.Sound(self) if sound else None
        if sound:
            uc.mem_map_ptr(0, card.SHARED, UC_PROT_ALL, self.sound.address)
            # PlaySoundEffect frees a null pointer less 42: free reads zeros at the top of memory and does nothing.
            uc.mem_map(0xFFFFF000, 0x1000)
        else:
            uc.mem_map(0, 0x110000)
        uc.mem_map(LOAD, 0x100000)
        uc.mem_map(HEAP, HEAP_SIZE)
        self.load()
        self.segments()
        self.start_block(list(arguments) + replay.options)
        uc.hook_add(UC_HOOK_INTR, self.guard(self.interrupt))
        uc.hook_add(UC_HOOK_INSN, self.guard(self.port_in), None, 1, 0, UC_X86_INS_IN)
        uc.hook_add(UC_HOOK_INSN, self.guard(self.port_out), None, 1, 0, UC_X86_INS_OUT)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED | UC_HOOK_MEM_WRITE_PROT, self.unmapped)
        self.hook(DELAY, self.delay)
        for address, microseconds, combat in waits:
            self.hook(address, lambda m=microseconds, c=combat:
                      self.advance(c if self.uc.mem_read(LOAD + IN_COMBAT, 1)[0] else m))

    @staticmethod
    def rows(path):
        import csv
        with (ROOT / path).open(newline="") as file:
            return list(csv.DictReader(file))

    # ---- set-up

    def load(self):
        for o in self.image.objects:
            self.uc.mem_write(LOAD + o.base, bytes(o.data[:o.stored]))
        for site, fixup in self.image.fixups.items():
            self.uc.mem_write(LOAD + site, struct.pack("<I", LOAD + fixup.target))
        self.uc.mem_write(LOAD + BIOS_TICK, b"\xcd\x1c\xcf")

    def segments(self):
        table = bytearray(8 * 512)
        table[8:16] = descriptor(0, 0xFFFFFFFF, 0x9A)
        table[16:24] = descriptor(0, 0xFFFFFFFF, 0x92)
        table[24:32] = descriptor(PSP, 0xFF, 0x92, 0)
        table[32:40] = descriptor(ENV, 0xFFF, 0x92, 0)
        if self.sound:
            table[64:72] = descriptor(0x400, 0xFF, 0x92, 0)     # the BIOS data, which a wait for the retrace reads
        self.uc.mem_write(GDT, bytes(table))
        self.uc.reg_write(UC_X86_REG_GDTR, (0, GDT, len(table) - 1, 0))
        for register, selector in ((UC_X86_REG_CS, CODE_SELECTOR), (UC_X86_REG_DS, DATA_SELECTOR),
                                   (UC_X86_REG_SS, DATA_SELECTOR), (UC_X86_REG_ES, PSP_SELECTOR),
                                   (UC_X86_REG_FS, 0), (UC_X86_REG_GS, 0)):
            self.uc.reg_write(register, selector)
        self.selectors.update({PSP_SELECTOR: PSP, ENV_SELECTOR: ENV})

    def start_block(self, arguments):
        tail = "".join(" " + a for a in arguments).encode()
        psp = bytearray(256)
        psp[0:2] = b"\xcd\x20"
        psp[0x2C:0x2E] = struct.pack("<H", ENV_SELECTOR)
        psp[0x80] = len(tail)
        psp[0x81:0x81 + len(tail) + 1] = tail + b"\r"
        self.uc.mem_write(PSP, bytes(psp))
        self.uc.mem_write(ENV, card.ENVIRONMENT if self.sound else b"PATH=C:\\\0\0\1\0C:\\HST.EXE\0")
        self.uc.reg_write(UC_X86_REG_ESP, LOAD + self.image.stack)

    def apply_sets(self):
        self.names = {}
        for area in ("game", "library", "miles"):
            path = ROOT / f"data/symbols/{area}.csv"
            if path.exists():
                self.names.update({r["name"]: int(r["address"], 16) for r in self.rows(path)})
        for name, kind, value in self.replay.sets:
            self.apply_set(name, kind, value)

    def apply_set(self, name, kind, value):
        width = {"char": 1, "short": 2, "int": 4}[kind]
        self.uc.mem_write(self.address_of(name), (value & (1 << 8 * width) - 1).to_bytes(width, "little"))

    def address_of(self, name):
        through = re.fullmatch(r"\*(\w+)(?:\[(\d+)\])?\+(\d+)", name)
        if through:                                     # *NAME[INDEX]+OFFSET: through a pointer variable
            variable = self.names.get(through[1]) or int(through[1], 16)
            pointer = int.from_bytes(self.uc.mem_read(LOAD + variable + 4 * int(through[2] or 0), 4), "little")
            if not pointer:
                raise ValueError(f"set {name}: the pointer is null")
            address = pointer + int(through[3])
        else:
            address = LOAD + (self.names.get(name) or int(name, 16))
        return address

    # ---- helpers

    def get(self, name):
        return self.uc.reg_read(REG32[name])

    def put(self, name, value):
        self.uc.reg_write(REG32[name], value & 0xFFFFFFFF)

    def carry(self, on):
        flags = self.uc.reg_read(UC_X86_REG_EFLAGS)
        self.uc.reg_write(UC_X86_REG_EFLAGS, flags | 1 if on else flags & ~1)

    def guard(self, function):
        """A hook must not raise through Unicorn: keep the exception and stop."""
        def run(uc, *arguments):
            try:
                return function(*arguments[:-1])
            except Exception as error:          # noqa: BLE001
                self.failure = error
                uc.emu_stop()
                return 0
        return run

    def hook(self, address, function):
        def run(uc, at, size, user):
            try:
                function()
            except Exception as error:          # noqa: BLE001
                self.failure = error
                uc.emu_stop()
        self.uc.hook_add(UC_HOOK_CODE, run, None, LOAD + address, LOAD + address)

    def unmapped(self, uc, access, address, size, value, user):
        """The game reads outside the sea map (src/platform/port/sea_map.c). Where a computer has no memory it reads FFh."""
        if access == UC_MEM_READ_UNMAPPED:
            for page in {address & 0xFFFFF000, (address + size - 1) & 0xFFFFF000}:
                if not any(first <= page <= last for first, last, _ in uc.mem_regions()):
                    uc.mem_map(page, 0x1000, UC_PROT_READ)
                    uc.mem_write(page, b"\xff" * 0x1000)
            return True
        self.failure = Stop(f"access to unmapped memory 0x{address:X}")
        return False

    def base_of(self, register):
        selector = self.uc.reg_read(register)
        return self.selectors.get(selector & ~3, 0)

    def pointer(self, register="edx"):
        return self.base_of(UC_X86_REG_DS) + self.get(register)

    def string(self, address, end=b"\0"):
        out = bytearray()
        while len(out) < 4096:
            c = self.uc.mem_read(address + len(out), 1)
            if bytes(c) == end:
                break
            out += c
        return out.decode("cp437")

    # ---- time, input, pictures

    def delay(self):
        self.advance(1000 * self.get("eax"))
        stack = self.get("esp")
        self.put("eip", struct.unpack("<I", self.uc.mem_read(stack, 4))[0])
        self.put("esp", stack + 4)

    def advance(self, microseconds):
        """Move the clock. A timer tick inside the step runs at its own time, and until its handler ends the clock
        and the pictures move alone, as with interrupts off."""
        self.record()
        noting = self.unpaced is not None and not self.in_tick
        if noting:
            self.note_work(microseconds)
        target = self.us + microseconds
        if self.in_tick or self.sound and self.sound.masked():
            self.us = target
            return
        if self.sound:
            self.sound.advance(target)
        while not self.sound and tick_us(self.ticks + 1) <= target:
            self.us = max(self.us, tick_us(self.ticks + 1))
            self.plain_tick()
            self.record()
        self.us = max(self.us, target)
        while self.next_event < len(self.events) and self.events[self.next_event][0] * 1000 <= self.us:
            _, kind, *values = self.events[self.next_event]
            self.next_event += 1
            if kind == "set":
                self.apply_set(*values)
            elif kind == "peek":
                name, width = values[0], {"char": 1, "short": 2, "int": 4}[values[1]]
                raw = bytes(self.uc.mem_read(self.address_of(name), width))
                print(f"peek {self.us // 1000} ms {name} = {int.from_bytes(raw, 'little', signed=True)}", flush=True)
            elif kind == "key":
                self.keys.append(values[0])
            elif kind == "move":
                dx, dy = 2 * (values[0] - self.mouse_x), values[1] - self.mouse_y
                self.mouse_x, self.mouse_y = values
                self.mouse_event(1, dx, dy)
            elif kind == "down":
                self.buttons |= values[0]
                self.mouse_event(2 if values[0] == 1 else 8)
            elif kind == "up":
                self.buttons &= ~values[0]
                self.mouse_event(4 if values[0] == 1 else 16)
            elif kind == "shot":
                self.png(self.output / f"{values[0]}.png", bytes(self.uc.mem_read(VGA, 64000)))
            elif kind == "end":
                raise Stop("end of the replay")
        if self.us > 3600 * 1000000:
            raise Stop("one virtual hour passed")
        if self.sound and self.us - self.flushed > FLUSH_US:
            # Without this, Unicorn itself hung after 298 s of the long replays: always at one instruction, not in a loop of
            # the game. Why is not known. It is the last step here, because nothing may run before the hook returns.
            self.flushed = self.us
            self.uc.ctl_flush_tb()
        if noting:
            self.spent = time.thread_time()

    def next_tick(self):
        """When the BIOS's own tick comes next, while the sound library does not run the timer."""
        while tick_us(self.ticks + 1) < self.sound.now:
            self.ticks += 1
        return tick_us(self.ticks + 1)

    def plain_tick(self):
        self.ticks += 1
        self.call_interrupt(TIMER_VECTOR)

    def call_interrupt(self, number):
        """Call the game's handler of INT 1Ch, or the sound library's of INT 08h, when there is one. The first chains to
        the old vector, which is CALLBACK_END, and the second to BIOS_TICK."""
        offset = self.vectors.get(number, (0, 0))[1]
        if offset not in GAME_CODE:
            return
        context = self.uc.context_save()
        stack = self.get("esp") - 256
        self.uc.mem_write(stack - 12, struct.pack("<III", LOAD + CALLBACK_END, CODE_SELECTOR, 0x202))
        self.put("esp", stack - 12)
        outer, self.in_tick = self.in_tick, True
        self.uc.emu_start(offset, LOAD + CALLBACK_END)
        self.in_tick = outer
        self.uc.context_restore(context)
        if self.failure is not None:
            raise self.failure

    def mouse_event(self, event, dx=0, dy=0):
        """Call the game's mouse handler as the DPMI host does: a far call with the state in the registers."""
        if self.mouse_handler is None or not self.mouse_handler[0] & event:
            return
        _, _, offset = self.mouse_handler
        context = self.uc.context_save()
        stack = self.get("esp") - 256
        self.uc.mem_write(stack - 8, struct.pack("<II", LOAD + CALLBACK_END, CODE_SELECTOR))
        for name, value in (("esp", stack - 8), ("eax", event), ("ebx", self.buttons), ("ecx", 2 * self.mouse_x),
                            ("edx", self.mouse_y), ("esi", dx), ("edi", dy)):
            self.put(name, value)
        self.uc.emu_start(offset, LOAD + CALLBACK_END)
        self.uc.context_restore(context)
        if self.failure is not None:
            raise self.failure

    def record(self):
        """One line for every picture that differs from the one before it."""
        screen = bytes(self.uc.mem_read(VGA, 64000))
        palette = bytes(self.palette)
        key = zlib.crc32(screen), zlib.crc32(palette)
        if key == self.last_picture:
            return
        self.last_picture = key
        state = 0
        for address, size in self.saved:
            state = zlib.crc32(bytes(self.uc.mem_read(LOAD + address, size)), state)
        seed = struct.unpack("<I", self.uc.mem_read(LOAD + RAND_SEED, 4))[0]
        number = len(self.lines)
        self.lines.append(f"{number} {self.us // 1000} {key[0]:08x} {key[1]:08x} {state:08x} {seed:08x}")
        if number in self.wanted:
            self.png(self.output / f"{number}.png", screen)
        if number == self.state_at:
            (self.output / "state.bin").write_bytes(b"".join(bytes(self.uc.mem_read(LOAD + a, s)) for a, s in self.saved))
            (self.output / "data.bin").write_bytes(bytes(self.uc.mem_read(LOAD + 0x90000, 0x2DE10)))
            (self.output / "low.bin").write_bytes(bytes(self.uc.mem_read(0, 0x10000)))
            (self.output / "screen.bin").write_bytes(screen)
            (self.output / "palette.bin").write_bytes(palette)
            raise Stop("the state of the wanted picture is written")

    def png(self, path, screen):
        rows = b"".join(b"\0" + screen[y * 320:(y + 1) * 320] for y in range(200))
        chunk = lambda kind, data: struct.pack(">I", len(data)) + kind + data \
            + struct.pack(">I", zlib.crc32(kind + data))
        colours = bytes((v << 2 | v >> 4) & 0xFF for v in self.palette)
        path.write_bytes(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", 320, 200, 8, 3, 0, 0, 0))
                         + chunk(b"PLTE", colours) + chunk(b"IDAT", zlib.compress(rows)) + chunk(b"IEND", b""))

    def watch_unpaced(self):
        """Find loops that run faster here than on the original's computer: CPU time goes by before a poll that
        moves the clock by 1 ms or less, many times at one place. {address: [passes, seconds of host CPU]}."""
        self.unpaced = collections.defaultdict(lambda: [0, 0.0])
        self.spent = time.thread_time()

    def note_work(self, microseconds):
        seconds = time.thread_time() - self.spent
        if microseconds <= 1000 and seconds > UNPACED_SECONDS:
            stack = self.uc.mem_read(self.get("esp"), 256)
            site = next((a - LOAD for a, in struct.iter_unpack("<I", bytes(stack))
                         if LOAD + 0x10B8B <= a < LOAD + 0x66DDC), 0)
            self.unpaced[site][0] += 1
            self.unpaced[site][1] += seconds

    def pace(self, address, passes=300):
        """Count the instructions of the passes through the loop at ADDRESS: {address: [count of each pass]}. 300 passes
        hold whole periods of the animated screens, which draw a new picture every 15 or 20 passes."""
        counts, state = [], {"count": 0, "hook": None}

        def one(uc, at, size, user):
            state["count"] += 1                     # a repeated string instruction counts each time, as in DOSBox

        def head(uc, at, size, user):
            if len(counts) >= passes:
                if state["hook"] is not None:
                    uc.hook_del(state["hook"])
                    state["hook"] = None
                return
            if state["hook"] is None:
                state["hook"] = uc.hook_add(UC_HOOK_CODE, one)
                uc.ctl_flush_tb()
            else:
                counts.append(state["count"])
            state["count"] = 0

        self.uc.hook_add(UC_HOOK_CODE, head, None, LOAD + address, LOAD + address)
        self.paces[address] = counts

    # ---- ports

    def port_in(self, port, size):
        if port == 0x3DA:
            self.advance(100)
            return 0x09 if self.us % FRAME_US >= FRAME_US - RETRACE_US else 0
        if port == 0x3C9:
            self.palette_at += 1
            return self.palette[(self.palette_at - 1) % 768]
        if port in (0x20, 0x21, 0x40, 0x60, 0x61, 0x64):
            return 0
        raise Stop(f"read of port 0x{port:X} at 0x{self.get('eip') - LOAD:05X}")

    def port_out(self, port, size, value):
        if port in (0x3C0, 0x3C6):                             # attribute controller, pixel mask
            return
        if port in (0x3C7, 0x3C8):
            self.palette_at = 3 * (value & 0xFF)
        elif port == 0x3C9:
            self.palette[self.palette_at % 768] = value & 0x3F
            self.palette_at += 1
        elif port == 0x43 and self.sound:
            self.sound.pit_low = None
        elif port == 0x40 and self.sound:
            if self.sound.pit_low is None:
                self.sound.pit_low = value & 0xFF
            else:
                self.sound.divisor, self.sound.pit_low = self.sound.pit_low | (value & 0xFF) << 8, None
        elif port not in (0x20, 0x21, 0x40, 0x43, 0x61, 0xA0, 0xA1):
            raise Stop(f"write of port 0x{port:X} at 0x{self.get('eip') - LOAD:05X}")

    # ---- interrupts

    def interrupt(self, number):
        handler = {0x10: self.video, 0x16: self.bios_keyboard, 0x21: self.dos, 0x2F: self.multiplex, 0x31: self.dpmi,
                   0x33: self.mouse, TIMER_VECTOR: lambda: self.call_interrupt(TIMER_VECTOR)}.get(number)
        if handler is None:
            raise Stop(f"interrupt 0x{number:X} at 0x{self.get('eip') - LOAD:05X}")
        handler()

    def unknown(self, what):
        raise Stop(f"{what}: eax 0x{self.get('eax'):X}, at 0x{self.get('eip') - LOAD:05X}")

    def multiplex(self):
        self.put("eax", self.get("eax") & ~0xFF)

    def bios_keyboard(self):
        self.unknown("BIOS keyboard call")

    def video(self):
        eax = self.get("eax")
        if eax >> 8 & 0xFF == 0:                                    # set mode
            self.uc.mem_write(VGA, bytes(64000))
        elif eax & 0xFFFF == 0x1017:                                # read colours
            first, count = self.get("ebx") & 0xFFFF, self.get("ecx") & 0xFFFF
            self.uc.mem_write(self.base_of(UC_X86_REG_ES) + self.get("edx"),
                              bytes(self.palette[3 * first:3 * (first + count)]))
        elif eax & 0xFFFF == 0x1012:                                # set colours
            first, count = self.get("ebx") & 0xFFFF, self.get("ecx") & 0xFFFF
            data = self.uc.mem_read(self.base_of(UC_X86_REG_ES) + self.get("edx"), 3 * count)
            self.palette[3 * first:3 * (first + count)] = bytes(v & 0x3F for v in data)
        elif eax & 0xFFFF == 0x1010:                                # set one colour
            index, ecx = self.get("ebx") & 0xFF, self.get("ecx")
            self.palette[3 * index:3 * index + 3] = bytes([self.get("edx") >> 8 & 0x3F, ecx >> 8 & 0x3F, ecx & 0x3F])
        else:
            self.unknown("video call")

    def mouse(self):
        function = self.get("eax") & 0xFFFF
        if function == 0:
            self.put("eax", 0xFFFF)
            self.put("ebx", 2)
        elif function in (1, 2, 7, 8, 0x0F, 0x1A):
            pass
        elif function == 0x0C:
            self.mouse_handler = (self.get("ecx") & 0xFFFF, self.uc.reg_read(UC_X86_REG_ES), self.get("edx"))
        elif function == 3:
            self.advance(1000)
            self.put("ebx", self.buttons)
            self.put("ecx", 2 * self.mouse_x)
            self.put("edx", self.mouse_y)
        elif function == 4:
            self.mouse_x, self.mouse_y = (self.get("ecx") & 0xFFFF) // 2, self.get("edx") & 0xFFFF
        else:
            self.unknown("mouse call")

    def find(self, name):
        """The path that DOS would open for NAME, in the game folder: without drive, in upper case."""
        parts = name.upper().replace("/", "\\").split(":")[-1].split("\\")
        return "/".join(p for p in parts if p not in ("", "."))

    def content(self, name):
        if name in self.files:
            return self.files[name]
        if name == "SOUND.CFG":
            return bytearray(card.SOUND_CFG if self.sound else SOUND_CFG)
        if name in self.replay.files:
            return bytearray(self.replay.files[name].read_bytes())
        path = self.game_dir
        for part in name.split("/"):
            found = [p for p in path.iterdir() if p.name.upper() == part] if path.is_dir() else []
            if not found:
                return None
            path = found[0]
        return bytearray(path.read_bytes()) if path.is_file() else None

    def open(self, create):
        name = self.find(self.string(self.pointer()))
        data = bytearray() if create else self.content(name)
        if data is None:
            self.put("eax", 2)
            return self.carry(True)
        self.files[name] = data
        handle = max(self.handles) + 1
        self.handles[handle] = [name, 0]
        self.put("eax", handle)
        self.carry(False)

    def dos(self):
        eax = self.get("eax")
        function, low = eax >> 8 & 0xFF, eax & 0xFF
        ebx = self.get("ebx") & 0xFFFF
        self.carry(False)
        if function == 0x30:                                        # DOS version
            self.put("eax", 0x0005)
            self.put("ebx", 0)
            self.put("ecx", 0)
        elif eax & 0xFFFF == 0xFF00:                                # DOS/4G present?
            self.put("eax", 0xFFFF0000 | 0xFF)
            self.uc.reg_write(UC_X86_REG_GS, 0)
        elif function == 0x25:
            self.vectors[low] = (self.uc.reg_read(UC_X86_REG_DS), self.get("edx"))
            if low == 8 and self.sound:
                self.sound.vector(self.get("edx") != LOAD + BIOS_TICK)
        elif function == 0x35:
            unset = (CODE_SELECTOR, LOAD + CALLBACK_END) if low in (0x09, TIMER_VECTOR) else (0, 0)
            if low == 8 and self.sound:
                unset = (CODE_SELECTOR, LOAD + BIOS_TICK)
            selector, offset = self.vectors.get(low, unset)
            self.uc.reg_write(UC_X86_REG_ES, selector)
            self.put("ebx", offset)
        elif function in (0x3C, 0x5B):
            self.open(create=True)
        elif function == 0x3D:
            self.open(create=False)
        elif function == 0x3E:
            self.handles.pop(ebx, None)
        elif function in (0x3F, 0x40, 0x42) and ebx not in self.handles:
            self.put("eax", BAD_HANDLE)                              # the game reads files that it never opened
            self.carry(True)
        elif function == 0x3F:
            name, at = self.handles[ebx] or (None, 0)
            data = self.files[name][at:at + self.get("ecx")] if name else b""
            self.uc.mem_write(self.pointer(), bytes(data))
            if name:
                self.handles[ebx][1] += len(data)
            self.put("eax", len(data))
        elif function == 0x40:
            data = bytes(self.uc.mem_read(self.pointer(), self.get("ecx")))
            entry = self.handles.get(ebx)
            if entry is None:
                self.console += data
            else:
                name, at = entry
                content = self.files[name]
                if not data:
                    del content[at:]
                content.extend(bytes(max(0, at - len(content))))
                content[at:at + len(data)] = data
                entry[1] += len(data)
            self.put("eax", len(data))
        elif function == 0x42:
            name, at = self.handles[ebx] or (None, 0)
            distance = (self.get("ecx") & 0xFFFF) << 16 | self.get("edx") & 0xFFFF
            if distance & 0x80000000:
                distance -= 1 << 32
            size = len(self.files[name]) if name else 0
            at = max(0, {0: 0, 1: at, 2: size}[low] + distance)
            if name:
                self.handles[ebx][1] = at
            self.put("eax", at & 0xFFFF)
            self.put("edx", at >> 16)
        elif function == 0x41:
            self.files.pop(self.find(self.string(self.pointer())), None)
        elif function == 0x43:                                      # attributes
            if self.content(self.find(self.string(self.pointer()))) is None:
                self.put("eax", 2)
                self.carry(True)
            else:
                self.put("ecx", 0x20)
        elif function == 0x44:                                      # ioctl: is the handle a device?
            self.put("edx", 0x80D3 if ebx <= 2 else 0x0002)
        elif function == 0x2C:                                      # time of day: the clock starts at noon
            self.advance(1000)
            seconds, hundredths = divmod(self.us // 10000, 100)
            minutes, seconds = divmod(seconds, 60)
            hours, minutes = divmod(minutes, 60)
            self.put("ecx", (12 + hours) % 24 << 8 | minutes)
            self.put("edx", seconds << 8 | hundredths)
        elif function == 0x2A:                                      # date: 1995-06-01, a Thursday
            self.advance(1000)
            self.put("ecx", 1995)
            self.put("edx", 6 << 8 | 1)
            self.put("eax", eax & ~0xFF | 4)
        elif function == 0x0B:
            self.advance(1000)
            self.put("eax", eax & ~0xFF | (0xFF if self.keys else 0))
        elif function in (0x01, 0x07, 0x08):
            while not self.keys:
                if self.next_event >= len(self.events):
                    raise Stop("waits for a key and the replay has no more events")
                self.advance(1000)
            self.put("eax", eax & ~0xFF | self.keys.popleft())
        elif function in (0x02, 0x06):
            self.console.append(self.get("edx") & 0xFF)
        elif function == 0x09:
            self.console += self.string(self.pointer(), b"$").encode("cp437")
        elif function == 0x19:
            self.put("eax", eax & ~0xFF | 2)
        elif function == 0x47:
            self.uc.mem_write(self.base_of(UC_X86_REG_DS) + self.get("esi"), b"\0")
        elif function in (0x1A, 0x33, 0x3B, 0x0E):
            pass
        elif function == 0x4A:
            pass
        elif function == 0x57:                                      # file date: 1995-06-01 12:00
            self.put("ecx", 12 << 11)
            self.put("edx", (1995 - 1980) << 9 | 6 << 5 | 1)
        elif function == 0x4C:
            raise Stop(f"the program exits with {low}")
        else:
            self.unknown("DOS call")

    def allocate(self, size):
        address = self.heap
        self.heap += (size + 0xFFF) & ~0xFFF
        if self.heap > HEAP + HEAP_SIZE:
            raise Stop("out of heap")
        return address

    def dpmi(self):
        function = self.get("eax") & 0xFFFF
        ebx, ecx, edx = self.get("ebx") & 0xFFFF, self.get("ecx") & 0xFFFF, self.get("edx") & 0xFFFF
        self.carry(False)
        if function == 0x000:                                       # allocate descriptors
            self.put("eax", self.next_selector)
            for _ in range(ecx):
                self.describe(self.next_selector, 0)
                self.next_selector += 8
        elif function == 0x001:
            self.selectors.pop(ebx, None)
        elif function == 0x007:
            self.describe(ebx, ecx << 16 | edx)
        elif function in (0x008, 0x009):
            pass
        elif function == 0x006:
            base = self.selectors.get(ebx & ~3, 0)
            self.put("ecx", base >> 16)
            self.put("edx", base & 0xFFFF)
        elif function == 0x100 and self.sound:                      # DOS memory, in paragraphs. The selector is the segment
            segment = self.sound.allocate(ebx)
            self.put("eax", segment)
            self.put("edx", segment)
        elif function == 0x101 and self.sound:
            self.sound.free(edx)
        elif function == 0x300 and self.sound:
            self.sound.simulate(self.base_of(UC_X86_REG_ES) + self.get("edi"), ebx & 0xFF)
        elif function == 0x200 and self.sound:                      # a real-mode vector
            offset, segment = struct.unpack("<HH", self.uc.mem_read(4 * (ebx & 0xFF), 4))
            self.put("ecx", segment)
            self.put("edx", offset)
        elif function == 0x201 and self.sound:
            self.uc.mem_write(4 * (ebx & 0xFF), struct.pack("<HH", edx, ecx))
        elif function == 0x100:
            address = getattr(self, "dos_top", 0x20000)
            self.dos_top = address + 16 * ebx
            if self.dos_top > 0x90000:
                raise Stop("out of DOS memory")
            selector = self.next_selector
            self.next_selector += 8
            self.describe(selector, address)
            self.put("eax", address >> 4)
            self.put("edx", selector)
        elif function in (0x101, 0x502, 0x600, 0x601, 0x702, 0x703, 0x900, 0x901):
            pass
        elif function == 0x200:
            self.put("ecx", 0)
            self.put("edx", 0)
        elif function in (0x201, 0x205):
            if function == 0x205:
                self.vectors[ebx & 0xFF] = (ecx, self.get("edx"))
        elif function == 0x204:
            selector, offset = self.vectors.get(ebx & 0xFF, (0, 0))
            self.put("ecx", selector)
            self.put("edx", offset)
        elif function == 0x400:
            self.put("eax", 0x005A)
            self.put("ebx", 5)
            self.put("ecx", 4)
            self.put("edx", 0x0870)
        elif function == 0x500:
            self.uc.mem_write(self.base_of(UC_X86_REG_ES) + self.get("edi"),
                              struct.pack("<I", HEAP + HEAP_SIZE - self.heap) + b"\xff" * 44)
        elif function == 0x501:
            address = self.allocate(ebx << 16 | ecx)
            self.put("ebx", address >> 16)
            self.put("ecx", address & 0xFFFF)
            self.put("esi", address >> 16)
            self.put("edi", address & 0xFFFF)
        else:
            self.unknown("DPMI call")

    def describe(self, selector, base):
        self.selectors[selector] = base
        self.uc.mem_write(GDT + (selector & ~7), descriptor(base, 0xFFFFFFFF if not base else 0xFFFFF, 0x92))

    # ---- running

    def watch(self, done):
        """Stop a run whose clock stands still. It only reads the clock: interrupting a healthy run changes it."""
        last, since = self.us, time.process_time()
        while not done.wait(1):
            if self.us != last:
                last, since = self.us, time.process_time()
            elif time.process_time() - since > 20:
                self.failure = Stop(f"a loop around 0x{self.get('eip') - LOAD:05X} does not move the clock: "
                                    "docs/timing.md")
                self.uc.emu_stop()
                return

    def run(self):
        """Run until the replay ends or something stops it. Returns the reason."""
        self.apply_sets()
        done = threading.Event()
        threading.Thread(target=self.watch, args=(done,), daemon=True).start()
        try:
            self.uc.emu_start(LOAD + self.image.entry, LOAD + CALLBACK_END)
            reason = "the program returned"
        except UcError as error:
            reason = f"{error} at 0x{self.get('eip') - LOAD:05X}"
        finally:
            done.set()
        if self.failure is not None:
            reason = str(self.failure) if isinstance(self.failure, Stop) else repr(self.failure)
        return reason
