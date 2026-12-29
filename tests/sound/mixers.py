#!/usr/bin/env python3
"""Vectors for tests/sound/mixers.c: the mixer routines, the output conversion and MssClearBuildBuffer of HST.EXE,
run in Unicorn. Also the mixes that MssMixSample sets up for samples of each format, rate, volume and pan.

    mixers.py <output folder>

The code of HST.EXE runs as in tests/platform/random_time.py: the objects at LOAD, the fixups applied as the game has
them, and each routine called with the registers and stack of a cdecl caller. The output folder gets mixers.txt:

    V <index> <hex>                  a volume table: 512 int32, channel 0 then channel 1, little-endian
    R <label> <flags> <fraction> <fstep> <step0> <step1> <volume> <start> <end> <source hex> <count> <build hex>
      <source offset> <build offset> <build hex after>
                                     one mix: flags with the registers and steps that the original had; the build
                                     offset counts int32 entries; start and end are offsets into the source, and the
                                     source hex has end + 8 bytes (the eight bytes past the end are read by the mix).
                                     The build hex after has count + GUARD entries: the guard entries past the end of
                                     the build buffer must not change, and a mix that starts with the buffer full
                                     writes one frame there.
    O <label> <format> <mode> <clip> <slot> <count> <size> <build hex> <dma hex> <dma hex after>
                                     MssOutputBuildBuffer on a DIG driver with two DMA slots of <size> bytes; the dma
                                     hex has 2 * size + REGION_PAD bytes
    C <label> <bytes> <build hex> <build hex after>
                                     MssClearBuildBuffer; the hex has bytes + GUARD_BYTES bytes, the last GUARD_BYTES
                                     of them the guard

Hex is lower case and "-" stands for empty hex. The original's table entry for the converter that a format selects
is checked first: a format whose entry is zero is not written (the original does not handle it), and a call that
faults for any other reason stops the run.
"""
import itertools
import random
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_X86, UC_MODE_32, Uc
from unicorn.x86_const import (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_EAX, UC_X86_REG_EBP, UC_X86_REG_EBX,
                               UC_X86_REG_ECX, UC_X86_REG_EDI, UC_X86_REG_EDX, UC_X86_REG_ES, UC_X86_REG_ESI,
                               UC_X86_REG_ESP, UC_X86_REG_FS, UC_X86_REG_GDTR, UC_X86_REG_GS, UC_X86_REG_SS)

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/mapping"))
from image import Image                                         # noqa: E402

LOAD = 0x400000                 # the objects stand this far above their LE addresses, as in tools/oracle/machine.py
TABLE = 0x7CF20                 # MssMixRoutineTable: 256 dwords; 0 to 127 converters, 128 to 255 mixers
MIX_SAMPLE, OUTPUT, CLEAR = LOAD + 0x7EC28, LOAD + 0x7EE29, LOAD + 0x7EEBB     # as the table: absolute
G_FLAGS, G_SAMPLE_POS, G_SOURCE_END = 0x98B30, 0x98B34, 0x98B38
G_BUILD_START, G_BUILD_END = 0x98B3C, 0x98B40
G_FRAC_STEP, G_STEP0, G_STEP1 = 0x98B44, 0x98B48, 0x98B4C
SCRATCH, SCRATCH_SIZE = 0x600000, 0x40000
RETURN = 0x640000               # the routines return here; the page is mapped and never run
STACK_TOP = SCRATCH + SCRATCH_SIZE - 0x100
SAMPLE = SCRATCH + 0x1000       # a Sample: 0x854 bytes, the volume table at +0x48
DIG = SCRATCH + 0x3000          # a DIG driver: the fields of MssMixSample and MssOutputBuildBuffer
SOURCE = SCRATCH + 0x4000       # the sample data (SOURCE_SIZE bytes)
BUILD = SCRATCH + 0x6000        # the build buffer
VOLUME = SCRATCH + 0x7000       # a volume table for direct calls of the routines
DMA = SCRATCH + 0x8000          # two DMA slots: the region of each case (2 * size + REGION_PAD bytes)
SIZES = (1, 2, 3, 9, 64, 255, 512, 1000, 2048)     # slot sizes: even, odd and one-byte slots, and a large one
REGION_PAD = 128                # bytes past the two slots: every write of a case lands inside the region
SOURCE_SIZE = 512
GUARD = 8                       # int32 entries past the build buffer that must not change
GUARD_INT = 0x5EED1234
GUARD_BYTES = bytes([0xA5]) * 16    # bytes past the buffer of a clear, which must not change
GDT = RETURN + 0x800            # a flat GDT: push ds and pop es need real selectors
CODE_SELECTOR, DATA_SELECTOR = 0x08, 0x10
SPECIAL = [0, 1, -1, 127, 128, -128, 255, 256, -256, 32767, 32768, -32768, -32769, 65535, -65536, 2 ** 31 - 1,
           -2 ** 31]
REGISTERS = dict(eax=UC_X86_REG_EAX, ebx=UC_X86_REG_EBX, ecx=UC_X86_REG_ECX, edx=UC_X86_REG_EDX,
                 esi=UC_X86_REG_ESI, edi=UC_X86_REG_EDI, ebp=UC_X86_REG_EBP)


class Original:
    """HST.EXE in Unicorn: flat 32-bit memory with the objects loaded at LOAD and the fixups applied."""

    def __init__(self):
        self.image = Image()
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        uc.mem_map(LOAD, 0x100000)
        uc.mem_map(SCRATCH, SCRATCH_SIZE)
        uc.mem_map(RETURN, 0x1000)
        for o in self.image.objects:
            uc.mem_write(LOAD + o.base, bytes(o.data[:o.stored]))
        for site, fixup in self.image.fixups.items():
            if fixup.kind == "off32":
                uc.mem_write(LOAD + site, struct.pack("<I", LOAD + fixup.target))
        self.segments()

    def segments(self):
        """Flat code and data segments, as the game has them, so that the segment pushes and pops work."""
        table = bytearray(8 * 4)
        table[8:16] = descriptor(0, 0xFFFFFFFF, 0x9A)
        table[16:24] = descriptor(0, 0xFFFFFFFF, 0x92)
        self.uc.mem_write(GDT, bytes(table))
        self.uc.reg_write(UC_X86_REG_GDTR, (0, GDT, len(table) - 1, 0))
        for register in (UC_X86_REG_CS, UC_X86_REG_DS, UC_X86_REG_SS, UC_X86_REG_ES, UC_X86_REG_FS,
                         UC_X86_REG_GS):
            selector = CODE_SELECTOR if register == UC_X86_REG_CS else DATA_SELECTOR
            self.uc.reg_write(register, selector)

    def read(self, address, size):
        return bytes(self.uc.mem_read(address, size))

    def u32(self, address):
        return struct.unpack("<I", self.read(address, 4))[0]

    def write(self, address, data):
        if data:
            self.uc.mem_write(address, bytes(data))

    def set_global(self, address, value):
        self.write(LOAD + address, struct.pack("<I", value & 0xFFFFFFFF))

    def get_global(self, address):
        return self.u32(LOAD + address)

    def call(self, address, args=(), **registers):
        """Calls the routine at address as cdecl: the arguments on the stack, removed by the caller. Returns the
        registers that the routine leaves, by name."""
        uc = self.uc
        esp = STACK_TOP
        for value in reversed(args):
            esp -= 4
            uc.mem_write(esp, struct.pack("<I", value & 0xFFFFFFFF))
        esp -= 4
        uc.mem_write(esp, struct.pack("<I", RETURN))
        uc.reg_write(UC_X86_REG_ESP, esp)
        for name, value in registers.items():
            uc.reg_write(REGISTERS[name], value & 0xFFFFFFFF)
        uc.emu_start(address, RETURN, 0, 5000000)
        assert uc.reg_read(UC_X86_REG_ESP) == esp + 4, "the routine did not return"
        return {name: uc.reg_read(register) for name, register in REGISTERS.items()}

    def converter(self, g):
        """The table entry of converter g (0 to 127): zero when the original does not handle it."""
        return self.u32(LOAD + TABLE + 4 * g)

    def mixer(self, flags):
        """The table entry of mixer routine flags (0 to 127): zero when the original does not handle it."""
        return self.u32(LOAD + TABLE + 4 * (128 + flags))


def descriptor(base, limit, access, flags=0x4):
    if limit > 0xFFFFF:
        limit, flags = limit >> 12, flags | 0x8
    return struct.pack("<HHBBBB", limit & 0xFFFF, base & 0xFFFF, (base >> 16) & 0xFF, access,
                       (limit >> 16) | flags << 4, (base >> 24) & 0xFF)


def random_int(rng):
    """An int32 that is often at a clip bound or a wrap point, as the build values are."""
    if rng.random() < 0.4:
        return rng.choice(SPECIAL)
    if rng.random() < 0.5:
        return rng.randint(-40000, 40000)
    return rng.randint(-2 ** 31, 2 ** 31 - 1)


def pack_ints(values):
    return struct.pack(f"<{len(values)}i", *values)


def unpack_ints(data):
    return list(struct.unpack(f"<{len(data) // 4}i", data))


def hex_or_dash(data):
    return data.hex() if data else "-"


def region_bytes(size):
    """The bytes of the DMA region of a case with slots of size bytes."""
    return 2 * size + REGION_PAD


def converter_index(format_bits, mode, clip):
    """The converter index g that MssOutputBuildBuffer computes: the format's low nibble, stereo for modes 2 and 3,
    16-bit for modes 1 and 3, clip, and planar for the two-plane format (0x20)."""
    g = format_bits & 0x0F
    if mode in (2, 3):
        g |= 0x10
    if mode in (1, 3):
        g |= 0x20
    if clip:
        g |= 0x40
    if format_bits & 0x20:
        g |= 0x08
    return g


def dig_fields(fields):
    """A DIG driver (0x100 bytes) with the given int fields at their offsets."""
    block = bytearray(0x100)
    for offset, value in fields.items():
        struct.pack_into("<I", block, offset, value & 0xFFFFFFFF)
    return bytes(block)


def mixer_direct(original, rng, flags, label, volumes, frames):
    """One call of the mixer routine of flags, with the registers and steps of the original's own calls. frames is 0
    for a build buffer that is full when the mix starts."""
    channels = 2 if flags & 0x01 else 1
    count = frames * channels
    end = rng.randint(0, 24 * 20 + 8)
    start = rng.randint(0, min(end, 8))
    # A frame that starts before the end reads its whole sample, so up to three bytes past it: the bytes after the end
    # are part of the vector.
    source = rng.randbytes(end + 8)
    if flags & 0x20:
        shift = (1 if flags & 0x02 else 0) + (1 if flags & 0x08 else 0)
        step0 = rng.randint(0, 5) << shift
        # The steps are random: the 8-bit mono resamplers add step0 and the carry, so step1 is not read at all, and the
        # others add step0 or step1 by the carry (manifest, Conditions). A step1 that is not step0 plus one proves both.
        step1 = rng.randint(0, 12) << shift
        fstep = rng.getrandbits(32)
    else:                       # the steps are not read without the resampling bit: random values prove it
        step0, step1, fstep = (rng.getrandbits(32) for _ in range(3))
    fraction = rng.getrandbits(32)
    volume = rng.randrange(len(volumes))
    build = [random_int(rng) for _ in range(count)]
    guard = [GUARD_INT] * GUARD

    original.write(SOURCE, source)
    original.write(BUILD, pack_ints(build + guard))
    original.write(VOLUME, volumes[volume])
    original.set_global(G_SOURCE_END, SOURCE + end)
    original.set_global(G_BUILD_END, BUILD + count * 4)
    original.set_global(G_FRAC_STEP, fstep)
    original.set_global(G_STEP0, step0)
    original.set_global(G_STEP1, step1)
    original.set_global(G_FLAGS, flags)
    # MssMixSample enters a routine with EAX and EBX zero: the routines write only AH and BH of them.
    done = original.call(original.mixer(flags), esi=SOURCE + start, edi=BUILD, ecx=fraction, edx=VOLUME, ebp=flags,
                         eax=0, ebx=0)
    after = unpack_ints(original.read(BUILD, (count + GUARD) * 4))
    return (f"R d{flags:02x}-{label} {flags} {fraction} {fstep} {step0} {step1} {volume} {start} {end} "
            f"{hex_or_dash(source)} {count} {hex_or_dash(pack_ints(build))} {done['esi'] - SOURCE} "
            f"{(done['edi'] - BUILD) // 4} {hex_or_dash(pack_ints(after))}")


def mixer_setup(original, rng, volumes, sample_mode, sample_flags, dig_mode, rate, out_rate, volume, pan, frames):
    """MssMixSample on a sample of the given format, rate, volume and pan, into a DIG driver of dig_mode. The mix is
    the one that the original makes: its flags and steps are read back from the globals it set."""
    channels = 2 if dig_mode in (2, 3) else 1
    count = frames * channels
    volume_index = rng.randrange(len(volumes))
    cursor = rng.randint(0, 8)
    source = rng.randbytes(SOURCE_SIZE + 8)           # and the eight bytes past the end, as in mixer_direct
    build = [random_int(rng) for _ in range(count)]

    original.write(DIG, dig_fields({0x14: out_rate, 0x18: dig_mode, 0x4C: count * 4, 0x50: BUILD}))
    sample = bytearray(0x854)
    # The fields that MssMixSample reads: driver, state, slot 0 data and length and cursor, slot 0, loop counter,
    # sample mode, sample flags, rate, volume, pan.
    struct.pack_into("<IIII", sample, 0, DIG, 1, SOURCE, 0)
    struct.pack_into("<I", sample, 0x10, SOURCE_SIZE)
    struct.pack_into("<I", sample, 0x18, cursor)
    struct.pack_into("<I", sample, 0x28, 0)
    struct.pack_into("<I", sample, 0x30, 0)
    struct.pack_into("<III", sample, 0x34, sample_mode, sample_flags, rate)
    struct.pack_into("<II", sample, 0x40, volume, pan)
    sample[0x48:0x848] = volumes[volume_index]
    original.write(SAMPLE, bytes(sample))
    original.write(SOURCE, source)
    original.write(BUILD, pack_ints(build + [GUARD_INT] * GUARD))

    original.call(MIX_SAMPLE, args=(SAMPLE,))
    flags = original.get_global(G_FLAGS)
    assert 0 <= flags < 128 and original.mixer(flags), f"flags {flags:#x} are not handled"
    assert original.u32(SAMPLE + 4) == 1 and original.u32(SAMPLE + 0x28) == 0, "the sample finished"
    assert original.get_global(G_BUILD_START) == BUILD and original.get_global(G_BUILD_END) == BUILD + count * 4
    start = original.get_global(G_SAMPLE_POS) - SOURCE
    end = original.get_global(G_SOURCE_END) - SOURCE
    assert start == cursor and end == SOURCE_SIZE, "the sample offsets do not match"
    done_at = original.u32(SAMPLE + 0x18)
    after = unpack_ints(original.read(BUILD, (count + GUARD) * 4))
    # The source is long enough that the build fills first: the routine returns with the source not yet at its end.
    assert done_at < end, "the mix ran out of source"
    return (f"R m{sample_mode}{sample_flags}{dig_mode}-{rate}-{out_rate}-{volume}-{pan} {flags} 2147483648 "
            f"{original.get_global(G_FRAC_STEP)} {original.get_global(G_STEP0)} {original.get_global(G_STEP1)} "
            f"{volume_index} {start} {end} {hex_or_dash(source)} {count} {hex_or_dash(pack_ints(build))} "
            f"{done_at} {count} {hex_or_dash(pack_ints(after))}")


def output_case(original, rng, format_bits, mode, clip, slot, count, size):
    """MssOutputBuildBuffer of a DIG driver with the given format, mode, clip and slot size, for one slot. Returns None
    when the converter the format selects is not in the table (the original does not handle it)."""
    g = converter_index(format_bits, mode, clip)
    if not original.converter(g):
        return None
    channels = 2 if mode in (2, 3) else 1
    region = region_bytes(size)
    build = [random_int(rng) for _ in range(count * channels)]
    before = rng.randbytes(region)
    original.write(DIG, dig_fields({0x10: size, 0x18: mode, 0x1C: format_bits, 0x2C: DMA, 0x30: DMA + size,
                                    0x48: count, 0x50: BUILD, 0x64: clip}))
    original.write(BUILD, pack_ints(build))
    original.write(DMA, before)
    original.call(OUTPUT, args=(DIG, slot))
    # The original stores the converter index in g_mixFlags, with the planar bit that the two-plane format adds.
    assert original.get_global(G_FLAGS) == g, f"g is {original.get_global(G_FLAGS):#x}, expected {g:#x}"
    after = original.read(DMA, region)
    return (f"O o{format_bits:02x}-{mode}-{clip}-{slot}-{count}-{size} {format_bits} {mode} {clip} {slot} {count} "
            f"{size} {hex_or_dash(pack_ints(build))} {hex_or_dash(before)} {hex_or_dash(after)}")


def clear_case(original, rng, nbytes):
    before = rng.randbytes(nbytes) + GUARD_BYTES
    original.write(DIG, dig_fields({0x4C: nbytes, 0x50: BUILD}))
    original.write(BUILD, before)
    original.call(CLEAR, args=(DIG,))
    after = original.read(BUILD, nbytes + len(GUARD_BYTES))
    return f"C c{nbytes} {nbytes} {hex_or_dash(before)} {hex_or_dash(after)}"


def main(folder):
    original = Original()
    rng = random.Random(20261224)
    volumes = [pack_ints([random_int(rng) for _ in range(512)]) for _ in range(8)]
    lines = [f"V {index} {table.hex()}" for index, table in enumerate(volumes)]

    handled = [flags for flags in range(128) if original.mixer(flags)]
    assert len(handled) == 72, f"{len(handled)} mixer routines, not 72"
    for flags in handled:
        for number in range(24):
            lines.append(mixer_direct(original, rng, flags, str(number), volumes, rng.randint(1, 24)))
    for flags in handled:
        lines.append(mixer_direct(original, rng, flags, "full", volumes, 0))

    grid = itertools.product((0, 1, 2, 3), (0, 1, 2, 3), (0, 1, 2, 3), (5512, 11025, 22050, 44100), (11025, 22050),
                             ((127, 64), (80, 64), (127, 32), (60, 48)))
    for sample_mode, sample_flags, dig_mode, rate, out_rate, (volume, pan) in grid:
        frames = rng.randint(1, 24)
        lines.append(mixer_setup(original, rng, volumes, sample_mode, sample_flags, dig_mode, rate, out_rate, volume,
                                 pan, frames))

    converters = [g for g in range(128) if original.converter(g)]
    assert len(converters) == 60, f"{len(converters)} converters, not 60"
    # The routine reads the format bits 0x1 to 0x8 and 0x20; bits 0x10, 0x40 and 0x80 must not change its output.
    formats = list(range(0x40)) + [0x40, 0x41, 0x48, 0x60, 0x80, 0x81, 0x88, 0xA0]
    combinations = [(f, m, c) for f in formats for m, c in itertools.product(range(4), (0, 1))]
    valid = [case for case in combinations if original.converter(converter_index(*case))]
    outputs = 0
    for size in SIZES:
        for format_bits, mode, clip in combinations:
            for slot in (0, 1):
                record = output_case(original, rng, format_bits, mode, clip, slot, rng.randint(1, 24), size)
                if record:
                    lines.append(record)
                    outputs += 1
    assert outputs == len(valid) * 2 * len(SIZES), f"{outputs} output cases, not {len(valid) * 2 * len(SIZES)}"

    for nbytes in (0, 1, 2, 3, 4, 5, 7, 8, 13, 16, 31, 64):
        lines.append(clear_case(original, rng, nbytes))

    (folder / "mixers.txt").write_text("\n".join(lines) + "\n")
    print(f"{len(lines)} records written: {len(handled)} routines, {outputs} output cases over {len(SIZES)} slot sizes, "
          f"{len(combinations) * 2 * len(SIZES) - outputs} zero-entry cases skipped")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
