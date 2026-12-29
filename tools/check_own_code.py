#!/usr/bin/env python3
"""Look for machine code of HST.EXE in builds of the standalone game.

    tools/box python3 tools/check_own_code.py build/cmake/headless/hst [...]

It follows the instructions of every original function (data/map/functions.csv) from its start, over jumps and switch
tables. No stretch of these instructions of 24 bytes or more may stand anywhere in the program. Tables of numbers between
the instructions do not count: the C source declares the same tables. Exit code 1 when a stretch is found.
"""
import csv
import struct
import sys
from pathlib import Path

from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_IMM, X86_OP_MEM

ROOT = Path(__file__).resolve().parents[1]
CODE_BASE, CODE_SIZE, CODE_OFFSET = 0x10000, 0x734CD, 0x5C854       # the code object and its place in the file
PIECE = 24
KINDS = ("game", "miles", "miles-asm", "runtime")
ENDS = ("ret", "retf", "iretd", "jmp", "ljmp")


def instructions(code, start, size, machine):
    """The bytes of the function's instructions, as a set of addresses."""
    found, todo, end = set(), [start], start + size
    while todo:
        at = todo.pop()
        while start <= at < end and at not in found:
            one = next(machine.disasm(code[at - CODE_BASE:at - CODE_BASE + 15], at, 1), None)
            if one is None:
                break
            found.update(range(at, at + one.size))
            if one.mnemonic[0] == "j" or one.mnemonic.startswith("loop"):
                target = one.operands[0]
                if target.type == X86_OP_IMM:
                    todo.append(target.imm)
                elif target.type == X86_OP_MEM and target.mem.scale == 4:       # a switch table
                    table = target.mem.disp - CODE_BASE
                    while 0 <= table <= CODE_SIZE - 4:
                        case, = struct.unpack_from("<I", code, table)
                        if not start <= case < end:
                            break
                        todo.append(case)
                        table += 4
            if one.mnemonic in ENDS:
                break
            at += one.size
    return found


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    machine = Cs(CS_ARCH_X86, CS_MODE_32)
    machine.detail = True
    code = (ROOT / "original/HST.EXE").read_bytes()[CODE_OFFSET:][:CODE_SIZE]
    known, covered, total = {}, 0, 0
    with (ROOT / "data/map/functions.csv").open(newline="") as file:
        for row in csv.DictReader(file):
            if row["kind"] not in KINDS:
                continue                                    # a table
            start, size = int(row["address"], 16), int(row["size"])
            places = instructions(code, start, size, machine)
            covered, total, run = covered + len(places), total + size, 0
            for at in range(start, start + size):
                run = run + 1 if at in places else 0
                if run >= PIECE:
                    first = at + 1 - PIECE
                    known.setdefault(code[first - CODE_BASE:first - CODE_BASE + PIECE], first)
    print(f"original: {covered} bytes of instructions in {total} bytes of functions")
    failed = 0
    for name in sys.argv[1:]:
        data = Path(name).read_bytes()
        runs = []
        for i in range(len(data) - PIECE + 1):
            address = known.get(data[i:i + PIECE])
            if address is None:
                continue
            if runs and runs[-1][0] + runs[-1][2] == i + PIECE - 1:
                runs[-1][2] += 1
            else:
                runs.append([i, address, PIECE])
        for at, address, size in runs[:5]:
            print(f"{name}: offset {at:#x} has {size} bytes of {address:#x}: {data[at:at + min(size, 40)].hex(' ')}")
        print(f"{name}: {len(data)} bytes, {len(runs)} stretches of the original's code")
        failed += bool(runs)
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
