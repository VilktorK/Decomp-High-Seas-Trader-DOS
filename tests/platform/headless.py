"""Vectors for headless.c: the clock, the events and the pictures of tools/oracle/machine.py, run in Unicorn.

    headless.py <output folder>

The output folder gets:
    replay.txt              a replay with every kind of line that the headless backend reads
    ops.txt                 the operations that headless.c runs, one per line:
                              seed N, screen K, palette K, state K  set the memory that the pictures show
                              poll N, mouse N, retrace N, wait N, clock  the calls that move the clock
    expected.txt            what the operations give: the event lines, as VgaInputEvent gets them, and one line
                            per operation (the clock after it, and the status of a retrace)
    expected_pictures.txt   the picture lines of the oracle

The calls are the ones the original makes, run as machine.py runs them: int 21h 0Bh (kbhit) and 2Ch (time), int 33h
function 3 (mouse state), the read of port 3DAh, and the delay routine at 0x71530 with its return address on the stack.
Every call moves the emulator's clock as docs/timing.md says.
"""
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/oracle"))
from machine import CALLBACK_END, LOAD, RAND_SEED, VGA, Machine        # noqa: E402
from replay_file import Replay                                          # noqa: E402

PLATFORM_EVENT_MOVE, PLATFORM_EVENT_BUTTON, PLATFORM_EVENT_KEY = 1, 2, 3
STATE_SHORTS, STATE_INTS, STATE_CHARS = 0xE0000, 0xE0010, 0xE0020      # free memory of the image, as the globals
REPLAY = """\
# Replay of tests/platform/headless.py: each kind of line that the headless backend reads.
set 0x1F00 char 3
set g_count int 9
set 0x97A7C int 77
file save.sav scene.sav
option -p
+5 move 50 60
+20 key space
+100 click 222 83 right
+300 key up
+50 down
+200 up right
+3 type Hi there! é
+500 key f10
+100 key a
+1000 move 10 20
+100 down right
+400 up right
+1500 key enter
+700 click 300 150
+2500 key esc
+1200 move 200 180
+100 type ok
"""
SCRIPT = [
    ("seed", 1234), ("screen", 1), ("palette", 1), ("state", 1), ("screen", 6),
    ("poll", 3), ("retrace", 140), ("wait", 200), ("screen", 2), ("clock", 0), ("retrace", 5),
    ("mouse", 2), ("palette", 2), ("wait", 1500), ("state", 2), ("screen", 7), ("seed", 99), ("poll", 1),
    ("wait", 0), ("retrace", 300), ("screen", 3), ("wait", 2000), ("clock", 0), ("poll", 5),
    ("state", 3), ("screen", 8), ("retrace", 160), ("wait", 1000), ("mouse", 20), ("screen", 4), ("wait", 1000),
    ("retrace", 60), ("palette", 3), ("poll", 30), ("state", 1), ("screen", 9), ("wait", 900), ("screen", 4),
    ("clock", 0), ("wait", 3000), ("poll", 40), ("retrace", 200), ("wait", 500), ("screen", 5), ("poll", 10),
    ("wait", 1000), ("retrace", 2),
]


def screen_bytes(k):
    """The picture of the operation: the formula the C test uses too."""
    return bytes((i * (k + 3) + (i >> 8) * k) & 0xFF for i in range(64000))


def palette_bytes(k):
    return bytes((i * (k + 1)) & 0x3F for i in range(768))


def state_pieces(k):
    """The registered globals: three shorts, two ints and five chars, as little-endian bytes."""
    shorts = [k * 100 + j * 7 - 50 for j in range(3)]
    ints = [k * 100000 + j * 12345 - 7 for j in range(2)]
    chars = [k * 3 + j * 11 - 20 for j in range(5)]
    return (b"".join((v & 0xFFFF).to_bytes(2, "little") for v in shorts),
            b"".join((v & 0xFFFFFFFF).to_bytes(4, "little") for v in ints),
            b"".join((v & 0xFF).to_bytes(1, "little") for v in chars))


class Events:
    """Writes the event lines of the replay as the game gets them, with the pointer as it is after each event."""

    def __init__(self, machine, out):
        self.machine, self.out = machine, out
        self.x, self.y, self.buttons, self.seen = 160, 100, 0, 0

    def collect(self):
        m = self.machine
        for index in range(self.seen, m.next_event):
            _, kind, *values = m.events[index]
            if kind == "move":
                self.x, self.y = values
                kind_code, key = PLATFORM_EVENT_MOVE, 0
            elif kind == "down":
                self.buttons |= values[0]
                kind_code, key = PLATFORM_EVENT_BUTTON, 0
            elif kind == "up":
                self.buttons &= ~values[0]
                kind_code, key = PLATFORM_EVENT_BUTTON, 0
            elif kind == "key":
                kind_code, key = PLATFORM_EVENT_KEY, values[0]
            else:
                raise AssertionError(f"the test replay has no {kind} event")
            self.out.append(f"event {m.us} {kind_code} {self.x} {self.y} {self.buttons} {key}\n")
        self.seen = m.next_event


def push_return(m):
    """The return address that the delay routine pops, as a call leaves it."""
    esp = m.get("esp") - 4
    m.uc.mem_write(esp, struct.pack("<I", LOAD + CALLBACK_END))
    m.put("esp", esp)


def main(folder):
    (folder / "replay.txt").write_text(REPLAY, encoding="utf-8")
    m = Machine(Replay(folder / "replay.txt"), ROOT / "original", folder)
    m.saved = [(STATE_SHORTS, 6), (STATE_INTS, 8), (STATE_CHARS, 5)]
    out, ops = [], []
    events = Events(m, out)

    for op, arg in SCRIPT:
        if op in ("seed", "screen", "palette", "state"):
            ops.append(f"{op} {arg}\n")
            if op == "seed":
                m.uc.mem_write(LOAD + RAND_SEED, struct.pack("<I", arg))
            elif op == "screen":
                m.uc.mem_write(VGA, screen_bytes(arg))
            elif op == "palette":
                m.palette[:] = palette_bytes(arg)
            else:
                shorts, ints, chars = state_pieces(arg)
                m.uc.mem_write(LOAD + STATE_SHORTS, shorts)
                m.uc.mem_write(LOAD + STATE_INTS, ints)
                m.uc.mem_write(LOAD + STATE_CHARS, chars)
        elif op == "clock":
            ops.append("clock\n")
            m.put("eax", 0x2C00)
            m.dos()
            events.collect()
            out.append(f"clock {m.us} {m.us // 1000}\n")
        elif op == "wait":
            ops.append(f"wait {arg}\n")
            push_return(m)
            m.put("eax", arg)
            m.delay()
            events.collect()
            out.append(f"wait {m.us}\n")
        else:
            ops.append(f"{op} {arg}\n")
            for _ in range(arg):
                if op == "retrace":
                    bit = 1 if m.port_in(0x3DA, 1) & 8 else 0
                    events.collect()
                    out.append(f"retrace {m.us} {bit}\n")
                elif op == "poll":
                    m.put("eax", 0x0B00)                    # kbhit
                    m.dos()
                    events.collect()
                    out.append(f"poll {m.us}\n")
                else:
                    m.put("eax", 0x0003)                    # mouse state
                    m.mouse()
                    events.collect()
                    out.append(f"mouse {m.us}\n")

    (folder / "ops.txt").write_text("".join(ops))
    (folder / "expected.txt").write_text("".join(out))
    (folder / "expected_pictures.txt").write_text("".join(line + "\n" for line in m.lines))
    print(f"{len(out)} lines, {len(m.lines)} pictures, {m.us // 1000} ms")
    assert events.seen == len(m.events), "not every event of the replay was due"


if __name__ == "__main__":
    main(Path(sys.argv[1]))
