# Rebuilding HST.EXE

    tools/box python3 tools/build.py --check

The output `build/exe/HST.EXE` is the original, byte for byte. `--clean` removes the linker's folder first.

## What goes into the link

| Bytes of the EXE | Where they come from |
|---|---|
| DOS/4GW extender in front (`0x0`–`0x26654`) | Copied from the user's `original/HST.EXE` |
| Game and graphics library | 11 object files from `src/game` and `src/library`, Watcom 9.5b |
| Miles sound library | 9 object files from `src/miles`: C with Watcom 10.0, assembly with NASM. `wlib` puts eight of them into a library |
| Variables of each file | `src/<area>/dos/<unit>_data.c`, compiled like the file itself and merged into its object |
| C runtime | The libraries of Watcom 9.5b |
| Headers, page tables, relocations | `wlink` 9.5b |
| 25 padding bytes | `data/leftovers.csv` |

No code and no data of the original goes into the link. `build.py` reads the original only for the extender and to
compare the result.

**The 25 padding bytes** stand behind texts of two Miles files, where the compiler fills up to a multiple of four.
Watcom 10.0 leaves old bytes of its own memory there, so they depend on what the compiler did before. They are never
read. `build.py` checks that each one stands between a zero byte and the next text.

## What `build.py` does to the objects

Four things in an object file do not follow from C source alone, because the original's names or tools are unknown:

- **Order of the variables without a value.** Watcom sorts them by size group and then by a hash of the names. Our names
  give another order, so `order_variables` puts them at the addresses of their `GLOBAL` marks.
- **Record borders in C files.** Watcom ends an object record after about 172 bytes of code, or when the names that the
  record mentions first fill 192 bytes. The linker keeps the relocations of a record together, so the length of names
  changes the relocation table. The 18 variables at `0x4DCFE` stand in one record, so the original's names had 8
  characters or fewer on average. `compile_unit` lets the compiler see short stand-in names for our variables and puts
  ours back into the object.
- **Record borders in assembly files.** NASM writes one record for 1024 bytes. The original's assembler began a new one
  between `0x7371E` and `0x738AD` in the timer file (mark `; RECORD:`).
- **The mixer table.** The original's macros wrote each routine and then its entry in the table, one after the other
  (mark `; ROUTINES:`).

None of this changes a byte of code or data. It only decides the order of entries in the relocation table.

## Facts about wlink 9.5

- The NT build reserves a 4 KB stack and crashes under Wine, so `tools/wlink.sh` runs the DOS build in DOSBox. `wlib`
  runs there too.
- A DOS/4GW program takes its start address from an object, not from the directive file.
- The LE module name is the output name as written: `name hst.exe`.
- The `preload` flag of the two LE objects comes from `segment class '...' preload`.
- The linker rewrites the header of `wstub.exe`; the result is the stub of the original.
- **Relocation records.** Each page collects its records in blocks of 512 bytes. The newest block is written
  first, records inside a block stay in the order of arrival. Records of one FIXUPP record of an object arrive
  backwards, records of different FIXUPP records and objects in order.

## What the relocation table proves

A new object file always begins a new record. So the table shows where the original's source files begin, also where the
code gives no sign. It gave the border at `0x67A82` ([map.md](map.md), Files), and it showed that the `ret` at `0x730F2`
is the runtime module `crwdata` and not a function of the Miles library.
