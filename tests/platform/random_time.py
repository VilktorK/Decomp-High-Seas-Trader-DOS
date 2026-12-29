"""Vectors for random_time.c: the original's rand, srand and __chp, run in Unicorn.

    random_time.py <output folder>

The code of HST.EXE runs as the game loads it: rand at 0x71FB0, srand at 0x71FD4 and the truncation __chp at 0x71394,
with the data object that holds the seed. The output folder gets random_time.txt, one line per call:

    S <seed> <state>         srand(seed), then the state (the seed word of the original)
    R <value> <state>        rand(), then the state
    T <value> <int>          __chp of the double value, then the int that the caller's fistp dword stores

A double is written with repr, which reads back exactly. Every result is also checked against a Python model
(the LCG and math.trunc) before it is written, so a bad emulation stops the run.
"""
import math
import random
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_X86, UC_MODE_32, Uc
from unicorn.x86_const import UC_X86_REG_EAX, UC_X86_REG_EDX, UC_X86_REG_ESP

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/mapping"))
from image import Image                                         # noqa: E402

LOAD = 0x400000                 # the objects stand this far above their LE addresses, as in tools/oracle/machine.py
RAND, SRAND, CHP = 0x71FB0, 0x71FD4, 0x71394
SEED = 0x97A7C                  # the seed word of rand in the data object
SCRATCH, SCRATCH_SIZE = 0x600000, 0x20000       # the stack and the operands of the truncation stub
STACK_TOP = SCRATCH + SCRATCH_SIZE - 0x100
IN, OUT64, OUT32 = SCRATCH, SCRATCH + 8, SCRATCH + 16
STUB = 0x640000                 # the stub calls __chp, the caller's fistp follows it
RETURN = STUB + 0x800           # rand and srand return here
INT_MIN, INT_MAX = -2 ** 31, 2 ** 31 - 1
MARK = 0xDEADBEEF               # rand and srand must leave EDX as it was


def stub_code():
    """fld qword [IN]; call __chp; fst qword [OUT64]; fistp dword [OUT32]. The end of the stub is where it stops."""
    code = b"\xdd\x05" + struct.pack("<I", IN)
    code += b"\xe8" + struct.pack("<i", (LOAD + CHP) - (STUB + len(code) + 5))
    code += b"\xdd\x15" + struct.pack("<I", OUT64)
    code += b"\xdb\x1d" + struct.pack("<I", OUT32)
    return code


class Original:
    """HST.EXE in Unicorn: flat 32-bit memory with the objects loaded at LOAD, the fixups applied as the game has them."""

    def __init__(self):
        self.image = Image()
        self.uc = uc = Uc(UC_ARCH_X86, UC_MODE_32)
        uc.mem_map(LOAD, 0x100000)
        uc.mem_map(SCRATCH, SCRATCH_SIZE)
        uc.mem_map(STUB, 0x1000)
        for o in self.image.objects:
            uc.mem_write(LOAD + o.base, bytes(o.data[:o.stored]))
        for site, fixup in self.image.fixups.items():
            if fixup.kind == "off32":
                uc.mem_write(LOAD + site, struct.pack("<I", LOAD + fixup.target))
        self.code = stub_code()
        uc.mem_write(STUB, self.code)

    def seed(self):
        return struct.unpack("<I", self.uc.mem_read(LOAD + SEED, 4))[0]

    def call(self, address, eax, edx):
        """Calls the routine at the linear address with EAX and EDX set; returns EAX and EDX when it returns."""
        uc = self.uc
        esp = STACK_TOP - 4
        uc.mem_write(esp, struct.pack("<I", RETURN))
        uc.reg_write(UC_X86_REG_ESP, esp)
        uc.reg_write(UC_X86_REG_EAX, eax)
        uc.reg_write(UC_X86_REG_EDX, edx)
        uc.emu_start(LOAD + address, RETURN, 0, 10000)
        assert uc.reg_read(UC_X86_REG_ESP) == STACK_TOP, "the routine did not return"
        return uc.reg_read(UC_X86_REG_EAX), uc.reg_read(UC_X86_REG_EDX)

    def srand(self, seed):
        _, edx = self.call(SRAND, seed, MARK)
        assert edx == MARK, "srand changed EDX"
        return self.seed()

    def rand(self):
        value, edx = self.call(RAND, 0, MARK)
        assert edx == MARK, "rand changed EDX"
        assert value <= 0x7FFF, f"rand returned {value:#x} in EAX"
        return value, self.seed()

    def truncate(self, value):
        """The double that __chp returns, and the int that the caller's fistp dword stores."""
        uc = self.uc
        uc.mem_write(IN, struct.pack("<d", value))
        uc.emu_start(STUB, STUB + len(self.code), 0, 1000)
        as_double = struct.unpack("<d", uc.mem_read(OUT64, 8))[0]
        as_int = struct.unpack("<i", uc.mem_read(OUT32, 4))[0]
        return as_double, as_int


def model_rand(state):
    state = (state * 1103515245 + 12345) & 0xFFFFFFFF
    return state, (state >> 16) & 0x7FFF


def model_int(value):
    """The int that fistp dword stores after __chp: the truncated value, or the x87 indefinite 0x80000000."""
    if math.isfinite(value) and INT_MIN <= math.trunc(value) <= INT_MAX:
        return math.trunc(value)
    return INT_MIN


def text(value):
    """A double as strtod reads it back exactly."""
    if math.isnan(value):
        return "-nan" if math.copysign(1.0, value) < 0 else "nan"
    return repr(value)


def truncation_inputs(rng):
    special = [0.0, -0.0, 0.5, -0.5, 0.9999999999999999, -0.9999999999999999, 1.0, -1.0, 1.5, -1.5, 2.5, -2.5,
               2.9999999999999996, -2.9999999999999996, 1e-300, -1e-300, 5e-324, -5e-324,
               2147483646.5, 2147483647.0, 2147483647.9999998, 2147483648.0, 2147483648.5,
               -2147483647.5, -2147483648.0, -2147483648.5, -2147483648.99, -2147483649.0, -2147483649.5,
               4294967295.5, -4294967296.5, 1e18, -1e18, 1e300, -1e300, 1.7976931348623157e308,
               -1.7976931348623157e308, math.inf, -math.inf, math.nan, -math.nan]
    yield from special
    for _ in range(3000):
        kind = rng.randrange(5)
        if kind == 0:
            yield struct.unpack("<d", rng.getrandbits(64).to_bytes(8, "little"))[0]
        elif kind == 1:
            yield rng.uniform(-1.0, 1.0) * 10.0 ** rng.randint(-20, 30)
        elif kind == 2:
            yield rng.uniform(-2.0 ** 31 - 2.0, 2.0 ** 31 + 2.0)
        elif kind == 3:
            yield rng.randint(INT_MIN, INT_MAX) + rng.random()
        else:
            yield rng.randint(INT_MIN - 1, INT_MAX + 1) + rng.choice([0.0, 0.5, 0.25, 0.75])


def main(folder):
    original = Original()
    rng = random.Random(20261224)
    lines = []
    assert original.seed() == 1, "the seed word does not start at 1"
    model = 1

    def rand_lines(count):
        nonlocal model
        for _ in range(count):
            value, state = original.rand()
            model, expected = model_rand(model)
            assert (value, state) == (expected, model), (value, state, expected, model)
            lines.append(f"R {value} {state}\n")

    rand_lines(20)                                  # the sequence from the start of the program
    seeds = [0, 1, 2, 12345, SEED, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF, MARK]
    seeds += [rng.getrandbits(32) for _ in range(40)]
    for seed in seeds:
        state = original.srand(seed)
        model = seed & 0xFFFFFFFF
        assert state == model, (seed, state)
        lines.append(f"S {seed} {state}\n")
        rand_lines(rng.randint(1, 80))
    rand_lines(3000)                                # a long run of one seed, through the wrap of the state

    for value in truncation_inputs(rng):
        as_double, as_int = original.truncate(value)
        if math.isnan(value):
            assert math.isnan(as_double)
        elif math.isinf(value):
            assert as_double == value
        else:
            assert as_double == float(math.trunc(value)), (value, as_double)
        assert as_int == model_int(value), (value, as_int)
        lines.append(f"T {text(value)} {as_int}\n")

    (folder / "random_time.txt").write_text("".join(lines))
    print(f"{len(lines)} vectors written")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
