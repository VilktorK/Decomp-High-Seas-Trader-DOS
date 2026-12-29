# Map of HST.EXE

`tools/mapping/map_exe.py` writes `data/map/`, except `runtime.csv`, the addresses of the runtime's names, which comes from
`match_libs.py`. Run order: `match_libs.py`, `map_exe.py`, `export.py`, `decompile.sh`. `map_exe.py --check` proves that every byte of the code has exactly one row.

## The runtime is Watcom 9.5b

`match_libs.py` places 148 library objects of the 9.5b tree byte for byte; the only unresolved name is
`main_`, which is the game. Release 9.5 places 119, 9.5a 135 and 9.5c 136, each with unresolved runtime names.
The game code itself was compiled with 9.5b too, and the Miles library with 10.0 (`data/flags.csv`).

## Code layout

| Range | Content |
|---|---|
| `0x10000`–`0x10010` | Start code of the runtime |
| `0x10010`–`0x10B8B` | Miles driver loader |
| `0x10B8B`–`0x66E6E` | Game |
| `0x66E6E`–`0x6C14E` | Graphics library of the game |
| `0x6C14E`–`0x6C8C2`, `0x712A3`–`0x730F4`, `0x73AEB`–`0x73B5E`, `0x7414D`–`0x7430F`, `0x7A0F3`–`0x7CF20`, `0x7EF16`–`0x834CD` | Watcom runtime |
| `0x6C8C2`–`0x712A3`, `0x73B5E`–`0x7414D` | Miles API, C with stack arguments |
| `0x730F4`–`0x73AEB` | Miles timers, assembly |
| `0x7430F`–`0x7A0F3` | Miles core |
| `0x7CF20`–`0x7EF16` | Miles mixers, assembly, with data tables in the code |

Switch tables stand right before the function that uses them.

## Files

A unit is one original source file. The game and its graphics library are eleven files (`GAME_FILES` in
`tools/mapping/map_exe.py`). Each border has these proofs:

- **Constants.** The constants of one file start at a multiple of 4. Behind the last one stand zero bytes up to the next
  multiple of 4. Padding stands behind the constants of `0x31F23`, `0x3E2DC`, `0x5B4F4`, `0x62382`, `0x66DDC` and
  `0x672CE`. A first constant that is not aligned, or that an earlier function uses too, proves that there is no border:
  `0x4DCFE` belongs to the file before it, and `0x66DDC` to the file of the save game.
- **Initialized locals.** Watcom puts the tables of `int t[] = {...}` in front of the first function of the file. The
  blocks at `0x3237F`, `0x3E965` and `0x538A3` are such tables: only functions far behind them use them.
- **Shared endings.** Watcom merges equal function endings of one file, so a jump into the middle of another function
  puts both in one file. A jump to the *start* of a function proves nothing: it is a last call, and the function can be
  in any file.
- **Calls.** A call sees the parameter types of a function only when its own file defines that function further up
  ([codegen.md](codegen.md), "Calls"). `DrawCommissionConfirm` (`0x493FD`) does not see those of `DrawPanel` (`0x37372`).
- **Marks.** The code that interrupts run is locked in memory. `0x6803A` and `0x6C144` are empty functions that only mark
  its start and end: the first and the last function of the library file. `0x6C144` jumps into `0x6803A`. With a border at
  `0x67F2B` the file would hold the ending `0x67FAC` too, and then `0x693CC` would be a jump and not a second copy.
- **Relocations.** Each file begins a new record in the relocation table ([relink.md](relink.md)). The table has a border
  between `0x67AB4` and `0x67B3D` that only a file from `0x67A82` on explains: the terrain and sprite columns, with their
  two texture tables.
- **The compiler.** Each of the eleven files compiles whole. A file over two borders stops with E1145.

A literal that stands twice proves nothing, because Watcom does not merge every equal literal of a file.

| File | Area | First function | Last function | Functions | Bytes |
|---|---|---|---|---|---|
| `m10010` | miles | `0x10018` | `0x10B67` | 23 | 2931 |
| `u10B8B` | game | `0x10B8B` | `0x31F23` | 137 | 137204 |
| `u3258B` | game | `0x3258B` | `0x3E2DC` | 72 | 50662 |
| `u3EB51` | game | `0x3EB51` | `0x4DCFE` | 44 | 62671 |
| `u4DE34` | game | `0x4DE34` | `0x52BF9` | 25 | 23151 |
| `u53AA1` | game | `0x53AA1` | `0x5D815` | 39 | 41662 |
| `u5DB71` | game | `0x5DB71` | `0x60F90` | 25 | 15260 |
| `u616FD` | game | `0x616FD` | `0x62382` | 14 | 3275 |
| `u623C8` | game | `0x623C8` | `0x66DDC` | 15 | 19110 |
| `u66E86` | library | `0x66E86` | `0x6797B` | 7 | 3092 |
| `u67A82` | library | `0x67A82` | `0x67FB2` | 11 | 1464 |
| `u6803A` | library | `0x6803A` | `0x6C089` | 90 | 16650 |
| `m6C8C2` | miles | `0x6C8C2` | `0x7120C` | 110 | 18913 |
| `m730F4` | miles | `0x730F4` | `0x73AC6` | 28 | 2553 |
| `m73B5E` | miles | `0x73B5E` | `0x74099` | 8 | 1519 |
| `m7430F` | miles | `0x74310` | `0x75B60` | 43 | 6504 |
| `m75C78` | miles | `0x75C78` | `0x7624E` | 8 | 1564 |
| `m762A0` | miles | `0x762A0` | `0x793E0` | 62 | 13520 |
| `m79764` | miles | `0x79764` | `0x7A075` | 7 | 2447 |
| `m7CF20` | miles | `0x7CF20` | `0x7EEE7` | 5 | 8182 |

A part is a piece of a file (`data/map/parts.csv`): neighbouring functions with up to 5 KB of code. `match.py` puts the parts of a file together
(`tools/join.py`) and compiles the whole file.

## Library objects in the exe

- `DOS/CLIB3R.LIB` (126): __stos, _strcmp, abort, allocfp, amodf, asctime, assert, atol, chainint, chk8087, chktty, cinit, close, cmain386, cprintf, cputs, cstart, cstart, d2ttime, d_getvec, d_setvec, delay, div, dosgtime, dosret, efgfmt, errno, exit, fclose, fdfs, fflush, fgetc, fgets, filelen, flush, flushall, fopen, fprintf, fprtf, fputc, fputs, fread, fscanf, fseek, fstat, ftell, fwrite, getch, getche, getctime, getenv, getpid, gmtime, grownear, heapen, hook387, init8087, initargv, initfile, initrtns, inp, int386, int386x, int386xa, ioalloc, ioexit, iomode, isalpha, isatty, isdigit, itoa, kbhit, labs, localtim, lseek, ltoa, memalloc, memcpy, memmove, memset, mktime, nfree, nmalloc, nmemneed, noefgfmt, open, outp, printf, prtf, putch, puts, qread, qsort, qwrite, rand, read, remove, sbrk386, scnf, segread, setbuf, setefg, setenvp, seterrno, setvbuf, sleep, sprintf, stack386, stk, strcat, strcpy, stricmp, strlen, strncmp, strncpy, strnicmp, strset, tell, time, timeutil, tolower, toupper, tzset, ungetc, unlink, write
- `MATH387R.LIB` (20): _matherr, atan387, ceil, cnvs2d, cvt, dosinite, fabs387, fchop, floor, frexp, ftos, log387, log87e, math2err, math87e, modf387, nan_inf, scale, sqrt387, strtod
- `DOS/EMU387.LIB` (1): emu387
- `MATH3R.LIB` (1): i64tos
