"""The sound hardware for the original: a Sound Blaster Pro 2 at port 220h, IRQ 7, DMA 1, and the real-mode drivers.

The Miles library calls its drivers with INT 66h in real mode, through DPMI function 0300h. The drivers are the game's own
files DRIVERS\\SBPRO.DIG and DRIVERS\\SBPRO2.MDI, 16-bit code that the library copies to DOS memory. They run here in a
second Unicorn, which shares the first 1088 KB of memory with the game. Their port accesses reach the card below: the
DSP with its DMA channel and its block interrupt, the mixer, and the OPL3.

Two kinds of events belong to the virtual clock: the ticks of the PIT, whose divisor the library programs, and the end of
each block that the DSP plays. Machine.advance runs them at their own times. Times are whole microseconds:
  a tick          as soon as the time since the last one is at least the divisor's counts at 1193182 Hz
  a block end     bytes * (256 - time constant) microseconds after the block began
Interrupts that come while a driver has them off wait for the next advance.

The log (sound.txt) has one line for each thing that can be heard, with its microsecond:
  <us> opl <register> <value>                        a register write of the OPL3 (bit 8 is the second bank)
  <us> dig <bytes> <us per byte> <stereo> <CRC-32>   a block that the DSP played: the checksum of its bytes
"""
import ctypes
import mmap
import struct
import zlib

from unicorn import UC_ARCH_X86, UC_HOOK_INSN, UC_HOOK_INTR, UC_HOOK_MEM_UNMAPPED, UC_MODE_16, UC_PROT_ALL, Uc
from unicorn.x86_const import *

SOUND_CFG = bytes([4, 1, 4, 1, ord("C")])       # what SETUP writes for a Sound Blaster Pro 2 at 220h, IRQ 7, DMA 1
ENVIRONMENT = b"PATH=C:\\\0AIL_DEBUG=AIL.LOG\0AIL_SYS_DEBUG=1\0\0\1\0C:\\HST.EXE\0"
LOG = "AIL.LOG"                                 # the Miles library writes its calls there: the file AIL_DEBUG names
LOG_FILE = 0x4BC8B4                             # g_logFile, its stream, where machine.py loads it
SHARED = 0x110000                               # real mode reaches 1088 KB
DOS_FIRST, DOS_PARAGRAPHS = 0x1000, 0x9000      # DOS memory, as HwDosMemory of the standalone game hands it out
STACK_SEGMENT, STACK, IRQ_STACK, SENTINEL = 0xFF00, 0xE000, 0xD000, 0xEFF0     # above 1 MB: nothing else is there
PIT_HZ, PIT_SCALE = 1193182, 1000000
BASE, IRQ, DMA = 0x220, 7, 1
DSP_VERSION = (3, 2)
STATUS_PORT = 0x3DA
INTERRUPTS_ON = 0x200
WORDS = dict(ax=UC_X86_REG_AX, bx=UC_X86_REG_BX, cx=UC_X86_REG_CX, dx=UC_X86_REG_DX, si=UC_X86_REG_SI, di=UC_X86_REG_DI)
CALL = struct.Struct("<8I9H")                   # the register block of DPMI function 0300h


class Sound:
    def __init__(self, machine):
        self.machine = machine
        self.memory = mmap.mmap(-1, SHARED)
        self.address = ctypes.addressof(ctypes.c_char.from_buffer(self.memory))
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_16)
        uc.mem_map_ptr(0, SHARED, UC_PROT_ALL, self.address)
        uc.hook_add(UC_HOOK_INSN, self.guard(self.port_in), None, 1, 0, UC_X86_INS_IN)
        uc.hook_add(UC_HOOK_INSN, self.guard(self.port_out), None, 1, 0, UC_X86_INS_OUT)
        uc.hook_add(UC_HOOK_INTR, self.guard(self.dos))
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self.guard(self.unmapped))
        self.depth, self.runs = 0, 0
        self.lines = []
        self.blocks = {}                        # the DOS memory: first paragraph -> length
        self.now = 0                            # the microsecond that the hardware has reached
        # the PIT
        self.hooked, self.divisor, self.pit_time, self.pit_low = False, 0, 0, None
        # the interrupt controller
        self.masks, self.in_service, self.read_service = [0, 0], 0, False
        # the DSP and its DMA channel
        self.reset, self.answers, self.command, self.mixer_at, self.mixer = 0, [], [], 0, bytearray(256)
        self.constant, self.block_size, self.period = 0, 0, 256
        self.running, self.auto, self.left, self.played, self.at = False, False, 0, 0, 0
        self.dma = dict(address=0, count=0, page=0, high=False)
        # the OPL3
        self.registers, self.timer = [0, 0], False
        self.memory[0x463:0x465] = struct.pack("<H", 0x3D4)     # the BIOS: the port of the display controller

    def guard(self, function):
        def run(uc, *arguments):
            try:
                return function(*arguments[:-1])
            except Exception as error:          # noqa: BLE001
                self.machine.failure = error
                uc.emu_stop()
                return 0
        return run

    def unmapped(self, access, address, size, value):
        raise RuntimeError(f"a sound driver reaches memory 0x{address:X}")

    # ---- the clock

    def masked(self):
        """Whether a driver runs with interrupts off."""
        return self.depth > 0 and not self.uc.reg_read(UC_X86_REG_EFLAGS) & INTERRUPTS_ON

    def next(self):
        """(microseconds until the next event, the event)."""
        events = []
        if self.hooked:
            events.append((max(0, -((self.pit_time - self.counts()) // PIT_HZ)), self.tick))
        else:
            events.append((self.machine.next_tick() - self.now, self.machine.plain_tick))
        if self.running:
            events.append((self.left * self.period - self.played, self.block_end))
        return min(events, key=lambda e: e[0])  # of two at one time, the PIT comes first

    def advance(self, target):
        while True:
            step, event = self.next()
            if self.now + step > target:
                break
            self.move(step)
            self.machine.us = max(self.machine.us, self.now)
            event()
            self.machine.record()
        self.move(target - self.now)

    def move(self, microseconds):
        self.now += microseconds
        if self.hooked:
            self.pit_time += microseconds * PIT_HZ
        if self.running:
            self.played += microseconds

    # ---- the PIT and its vector

    def counts(self):
        return (self.divisor or 0x10000) * PIT_SCALE

    def tick(self):
        self.pit_time -= self.counts()
        self.machine.call_interrupt(8)

    def vector(self, hooked):
        """The vector of INT 08h is set: by the library, or back to the BIOS."""
        self.hooked, self.pit_time = hooked, 0

    # ---- DOS memory, first fit, as DosAllocate of the standalone game

    def allocate(self, paragraphs):
        at = DOS_FIRST
        for start, length in sorted(self.blocks.items()):
            if start - at >= paragraphs:
                break
            at = start + length
        if at + paragraphs > DOS_FIRST + DOS_PARAGRAPHS:
            raise RuntimeError("out of DOS memory")
        self.blocks[at] = paragraphs
        self.memory[16 * at:16 * (at + paragraphs)] = bytes(16 * paragraphs)
        return at

    def free(self, segment):
        self.blocks.pop(segment, None)

    # ---- real mode

    def get(self, name):
        return self.uc.reg_read(WORDS[name])

    def put(self, name, value):
        self.uc.reg_write(WORDS[name], value & 0xFFFF)

    def run(self, segment, offset, stack, flags):
        """Run an interrupt handler of a driver up to its IRET."""
        uc = self.uc
        for register, value in ((UC_X86_REG_SS, STACK_SEGMENT), (UC_X86_REG_SP, stack - 6), (UC_X86_REG_CS, segment),
                                (UC_X86_REG_EFLAGS, 2)):
            uc.reg_write(register, value)
        at = 16 * STACK_SEGMENT + stack - 6
        self.memory[at:at + 6] = struct.pack("<HHH", SENTINEL, STACK_SEGMENT, flags)
        self.depth += 1
        uc.emu_start(16 * segment + offset, 16 * STACK_SEGMENT + SENTINEL)
        self.depth -= 1
        if self.machine.failure is not None:
            raise self.machine.failure

    def simulate(self, address, number):
        """DPMI function 0300h: the interrupt NUMBER in real mode, with the registers of the block at ADDRESS."""
        uc = self.machine.uc
        block = list(CALL.unpack(uc.mem_read(address, CALL.size)))
        edi, esi, _, _, ebx, edx, ecx, eax, _, es, ds = block[:11]
        offset, segment = struct.unpack("<HH", self.memory[4 * number:4 * number + 4])
        self.runs += 1
        if eax & 0xFFFF == 0x300 or self.runs % 5000 == 0 and not self.depth:
            self.uc.ctl_flush_tb()              # a driver that was just loaded, or the flush that FLUSH_US in machine.py explains
        outer = self.uc.context_save()
        for name, value in dict(ax=eax, bx=ebx, cx=ecx, dx=edx, si=esi, di=edi).items():
            self.put(name, value)
        self.uc.reg_write(UC_X86_REG_DS, ds)
        self.uc.reg_write(UC_X86_REG_ES, es)
        self.run(segment, offset, STACK - 0x800 * self.depth, INTERRUPTS_ON | 2)
        for index, name in ((0, "di"), (1, "si"), (4, "bx"), (5, "dx"), (6, "cx"), (7, "ax")):
            block[index] = block[index] & ~0xFFFF | self.get(name)
        uc.mem_write(address, CALL.pack(*block))
        self.uc.context_restore(outer)

    def interrupt(self):
        """The card's interrupt line: the driver's own handler, when it is installed and the line is not masked."""
        offset, segment = struct.unpack("<HH", self.memory[4 * (8 + IRQ):4 * (8 + IRQ) + 4])
        if self.masks[0] & 1 << IRQ or not segment:
            return
        outer = self.uc.context_save()
        self.in_service |= 1 << IRQ
        self.run(segment, offset, IRQ_STACK, 2)
        self.uc.context_restore(outer)

    def dos(self, number):
        """The DOS calls of the music driver: it reads its instruments from the file that the library names."""
        if number != 0x21:
            raise RuntimeError(f"interrupt 0x{number:X} in a sound driver")
        machine, function, carry = self.machine, self.get("ax") >> 8, False
        entry = machine.handles.get(self.get("bx"))
        data_at = 16 * self.uc.reg_read(UC_X86_REG_DS) + self.get("dx")
        if function == 0x3D:
            end = self.memory.find(b"\0", data_at)
            name = machine.find(self.memory[data_at:end].decode("cp437"))
            content = machine.content(name)
            if content is None:
                self.put("ax", 2)
                carry = True
            else:
                machine.files[name] = content
                handle = max(machine.handles) + 1
                machine.handles[handle] = [name, 0]
                self.put("ax", handle)
        elif function in (0x3F, 0x42) and entry is None:
            self.put("ax", 6)
            carry = True
        elif function == 0x3F:
            data = machine.files[entry[0]][entry[1]:entry[1] + self.get("cx")]
            self.memory[data_at:data_at + len(data)] = bytes(data)
            entry[1] += len(data)
            self.put("ax", len(data))
        elif function == 0x42 and self.get("ax") & 0xFF == 0:
            entry[1] = self.get("cx") << 16 | self.get("dx")
            self.put("dx", entry[1] >> 16)
            self.put("ax", entry[1])
        elif function == 0x3E:
            machine.handles.pop(self.get("bx"), None)
        else:
            raise RuntimeError(f"DOS function 0x{self.get('ax'):X} in a sound driver")
        flags = self.uc.reg_read(UC_X86_REG_EFLAGS)
        self.uc.reg_write(UC_X86_REG_EFLAGS, flags | 1 if carry else flags & ~1)

    def calls(self):
        """The library's own log: the file, and what still stands in the buffer of its stream while it is open."""
        machine = self.machine
        written, stream = bytes(machine.files.get(LOG, b"")), struct.unpack("<I", machine.uc.mem_read(LOG_FILE, 4))[0]
        if not stream:
            return written
        at, _, start, _, handle = struct.unpack("<5I", machine.uc.mem_read(stream, 20))    # Watcom's FILE
        if (machine.handles.get(handle) or (None,))[0] != LOG:
            return written
        return written + bytes(machine.uc.mem_read(start, at - start))

    # ---- the ports

    def log(self, *words):
        self.lines.append(" ".join((str(self.machine.us), *words)))

    def port_in(self, port, size):
        if port == STATUS_PORT:
            return self.machine.port_in(port, size)
        if port in (BASE, BASE + 2, BASE + 8, 0x388, 0x38A):
            return 0xC0 if self.timer else 0
        if port == BASE + 5:
            return self.mixer[self.mixer_at]
        if port == BASE + 6:
            return 0xFF
        if port == BASE + 0xA:
            return self.answers.pop(0) if self.answers else 0xFF
        if port == BASE + 0xC:
            return 0x7F                                         # bit 7 clear: the DSP takes a command
        if port == BASE + 0xE:
            return 0xFF if self.answers else 0x7F
        if port == 0x20:
            return self.in_service if self.read_service else 0
        if port in (0x21, 0xA1):
            return self.masks[port == 0xA1]
        if 220 <= port < 236:                                   # the game gives the port in decimal: nothing is there
            return 0xFF
        raise RuntimeError(f"a sound driver reads port 0x{port:X}")

    def port_out(self, port, size, value):
        value &= 0xFF
        channel = self.dma
        if port in (BASE, BASE + 8, 0x388):
            self.registers[0] = value
        elif port in (BASE + 2, 0x38A):
            self.registers[1] = value
        elif port in (BASE + 1, BASE + 9, 0x389):
            self.opl(self.registers[0], value)
        elif port in (BASE + 3, 0x38B):
            self.opl(0x100 | self.registers[1], value)
        elif port == BASE + 4:
            self.mixer_at = value
        elif port == BASE + 5:
            self.mixer[self.mixer_at] = value
        elif port == BASE + 6:
            if self.reset and not value:
                self.answers, self.command, self.running = [0xAA], [], False
            self.reset = value
        elif port == BASE + 0xC:
            self.dsp(value)
        elif port == 0x20:
            if value == 0x0B:
                self.read_service = True
            elif value == 0x20:
                self.in_service &= self.in_service - 1
        elif port in (0x21, 0xA1):
            self.masks[port == 0xA1] = value
        elif port == 0x0C:
            channel["high"] = False
        elif port in (2 * DMA, 2 * DMA + 1):
            name = "count" if port & 1 else "address"
            channel[name] = channel[name] & 0xFF | value << 8 if channel["high"] else channel[name] & 0xFF00 | value
            channel["high"] = not channel["high"]
        elif port == 0x83:
            channel["page"] = value
        elif port in (0x0A, 0x0B) and value & 3 == DMA:
            pass                                                # the drivers mask the channel only while they set it
        elif not 220 <= port < 236:
            raise RuntimeError(f"a sound driver writes port 0x{port:X}")

    def opl(self, register, value):
        self.log("opl", f"{register:03x}", f"{value:02x}")
        if register == 4:
            self.timer = False if value & 0x80 else self.timer or bool(value & 1)

    # ---- the DSP

    def dsp(self, value):
        self.command.append(value)
        code, *rest = self.command
        if len(rest) < {0x40: 1, 0x48: 2, 0x14: 2}.get(code, 0):
            return
        self.command = []
        if code == 0xE1:
            self.answers += DSP_VERSION
        elif code == 0x40:
            self.constant = rest[0]
            self.period = 256 - rest[0]
        elif code == 0x48:
            self.block_size = (rest[0] | rest[1] << 8) + 1
        elif code == 0x14:                                      # play one block
            self.start(False, (rest[0] | rest[1] << 8) + 1)
        elif code == 0x1C:                                      # play blocks until told otherwise
            self.start(True, self.block_size)
        elif code == 0xD0:
            self.running = False
        elif code == 0xD4:
            self.running = True
        elif code not in (0xD1, 0xD3):                          # the speaker, which the card's DAC does not need
            raise RuntimeError(f"DSP command 0x{code:X}")

    def start(self, auto, count):
        self.running, self.auto, self.left, self.played, self.at = True, auto, count, 0, 0

    def block_end(self):
        start = (self.dma["page"] << 16 | self.dma["address"]) + self.at
        if self.auto:
            data = self.memory[start:start + self.left]
            stereo = self.mixer[0x0E] >> 1 & 1
            self.log("dig", str(self.left), str(self.period), str(stereo), f"{zlib.crc32(data):08x}")
            self.at = (self.at + self.left) % (self.dma["count"] + 1)
        self.running, self.played = self.auto, 0
        self.interrupt()
