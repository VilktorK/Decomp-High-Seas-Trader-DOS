"""Runs the original's palette writes and mouse callback in Unicorn and writes what they do, for tests/platform/vga.c.

    tools/box tools/check_platform.sh vga

check_tests.py runs this in the sandbox with the output folder as argument. It writes:

    palette.txt  for each palette: the port writes that SetVgaPalette (0x68DB2) makes, and the DAC after them
    mouse.txt    for each mouse event: the event, and the state that the mouse callback (0x6849C) leaves in the
                 game's globals. The callback is called as the oracle's dispatch calls it (tools/oracle/machine.py).
"""
import random
import struct
import sys
import types
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/oracle"))
import machine as oracle                                 # noqa: E402
from unicorn import UC_HOOK_INSN                         # noqa: E402
from unicorn.x86_const import UC_X86_INS_OUT             # noqa: E402

SET_VGA_PALETTE = 0x68DB2
MOUSE_CALLBACK = 0x6849C
MOUSE_SCALE = 0xBC8AC
# The globals that the callback writes, in the order of the state lines of mouse.txt (data/symbols/library.csv).
STATE = [("g_mouseEventMask", 0x976BE, 2), ("g_mouseDirty", 0x976C0, 2), ("g_mouseX", 0x976D8, 2),
         ("g_mouseY", 0x976DA, 2), ("g_mouseLeftUpUnk", 0x976C2, 2), ("g_mouseLeftDownUnk", 0x976C4, 2),
         ("g_mouseRightUpUnk", 0x976C6, 2), ("g_mouseRightDownUnk", 0x976C8, 2),
         ("g_mouseLeftUpLatchUnk", 0x976CA, 2), ("g_mouseRightDownLatchUnk", 0x976CC, 2),
         ("g_mouseLeftHeld", 0x976CE, 2), ("g_mouseRightHeld", 0x976D0, 2),
         ("g_mouseRightDownHeldUnk", 0x976D2, 2), ("g_mouseHandlerBusy", 0x97704, 4)]


def machine():
    replay = types.SimpleNamespace(events=[], sets=[], options=[], files={})
    return oracle.Machine(replay, ROOT / "original", None)


def call(m, address, **registers):
    """Calls the code at ADDRESS as a near call with the registers given, and returns when it returns."""
    uc, saved = m.uc, m.uc.context_save()
    stack = m.get("esp") - 256
    uc.mem_write(stack - 4, struct.pack("<I", oracle.LOAD + oracle.CALLBACK_END))
    m.put("esp", stack - 4)
    for name, value in registers.items():
        m.put(name, value)
    uc.emu_start(oracle.LOAD + address, oracle.LOAD + oracle.CALLBACK_END)
    uc.context_restore(saved)
    if m.failure is not None:
        raise m.failure


def read(m, address, size):
    return int.from_bytes(bytes(m.uc.mem_read(oracle.LOAD + address, size)), "little")


def palettes(m, folder):
    writes = []

    def log(uc, port, size, value, user):
        writes.append((port, value & 0xFF))

    m.uc.hook_add(UC_HOOK_INSN, log, None, 1, 0, UC_X86_INS_OUT)
    buffer = m.allocate(768)
    rng = random.Random(5)
    cases = [bytes(768), bytes((i * 7 + j) % 64 for i in range(256) for j in range(3)),
             bytes(rng.randrange(256) for _ in range(768)), bytes((i * 3 + j * 11) % 64 for i in range(256) for j in range(3))]
    lines = []
    for number, case in enumerate(cases):
        m.uc.mem_write(buffer, case)
        writes.clear()
        call(m, SET_VGA_PALETTE, eax=buffer)
        lines.append(f"case {number}")
        lines += [f"write {port} {value}" for port, value in writes]
        lines.append("dac " + " ".join(str(v) for v in m.palette))
    (folder / "palette.txt").write_text("\n".join(lines) + "\n")


def mouse(m, folder):
    m.mouse_handler = (0x1F, oracle.CODE_SELECTOR, oracle.LOAD + MOUSE_CALLBACK)
    for _, address, size in STATE:
        m.uc.mem_write(oracle.LOAD + address, bytes(size))
    m.uc.mem_write(oracle.LOAD + MOUSE_SCALE, struct.pack("<h", 2))
    m.mouse_x, m.mouse_y, m.buttons = 160, 100, 0
    rng = random.Random(33)
    lines = []
    for _ in range(400):
        x, y = rng.randrange(320), rng.randrange(200)
        if rng.random() < 0.5:
            kind, buttons = "move", 0
        else:
            kind, buttons = "button", rng.randrange(4)
        # One callback per event, with the condition bits of everything it changed: the move (motion in driver units,
        # twice x) and the buttons, as the oracle's dispatch gives them.
        condition, dx, dy = 0, 0, 0
        if kind == "move" or (x, y) != (m.mouse_x, m.mouse_y):
            dx, dy = 2 * (x - m.mouse_x), y - m.mouse_y
            m.mouse_x, m.mouse_y = x, y
            condition |= 1
        if kind == "button":
            for bit, down, up in ((1, 2, 4), (2, 8, 16)):
                if (m.buttons ^ buttons) & bit:
                    m.buttons ^= bit
                    condition |= down if buttons & bit else up
        if condition:
            m.mouse_event(condition, dx, dy)
        lines.append(f"event {kind} {x} {y} {buttons}")
        lines.append("state " + " ".join(str(read(m, address, size)) for _, address, size in STATE))
    (folder / "mouse.txt").write_text("\n".join(lines) + "\n")


def main():
    folder = Path(sys.argv[1])
    m = machine()
    palettes(m, folder)
    mouse(m, folder)


if __name__ == "__main__":
    main()
