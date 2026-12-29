# Writing the C source

Goal: C that Watcom compiles to the exact bytes of the original, and that reads like a program. The same files also build
the standalone game, so they follow the source rules below.

The source of a part is `src/<area>/parts/<part>.c`. Game and library parts include `hst.h`; Miles parts include
`"miles/miles.h"` (which includes `ail.h`), see `docs/miles-patterns.md`. The parts of a unit are compiled as one file, so
a change in one function can change another function of the unit.

## Evidence

`tools/mapping/export.py --evidence` writes `build/evidence/<part>/`: `info.txt`, `code.asm` and `code.c` with our names.
`code.asm` is the truth. `code.c` is a hint: its types and argument counts are guesses. The rules of the compiler are in
`docs/codegen.md` and `docs/compiler-patterns.md`.

- Record layouts are in `src/include/types.h`, the arrays of records in `data/symbols/tables.csv`. In `code.asm`
  an address inside such an array reads `g_ships[0].mastDamage[0]`; with an index register that means
  `g_ships[i].mastDamage[j]`. A name of `data/symbols/covered.csv` is not declared: use the record field.
- `mov eax, [x - 3]; sar eax, 24` reads the plain `char` variable `x` (`docs/codegen.md`, "Calls").

## Form

```c
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x00032624 */
int RandomBelow(unsigned int limit)
{
    if (limit != 0)
        return rand() % limit;
    return 0;
}
```

- All functions of the part, in address order, each with its mark.
- `hst.h` declares all functions and variables of the game. Miles functions are in `ail.h`. A declaration changes only when
  the original's bytes prove it. Never declare a name a second time, never hide one with `#define`, and never cast a
  function: the whole file is compiled at once.
- Write what a programmer would have written. No pointer cast to read a variable another way, no `* 1`, no cast that
  changes nothing, no macro that only the decompilation needs. When only such a form gives the right bytes, the cause is
  somewhere else: a type, an earlier statement, or a local too many.
- Functions are never `static`: the matcher finds them by their public names.

## Source rules

- C89: declarations at the start of a block.
- `int`, `short`, `char`, `unsigned`. No `long`. A pointer never goes through an `int`.
- Hardware only through `HW_IN`, `HW_OUT`, `HW_INT`, `VGA_MEMORY` of `platform/hw.h`. Binary files only through
  `DISK_READ32`, `DISK_WRITE32` and the 16-bit and 8-bit forms of `platform/disk.h`.
- `HW_IDLE();` in every loop that only waits for the mouse or the keyboard. `HW_PACE(microseconds, polls);` at the top of
  every loop whose speed was the speed of the computer, with the same row in `tools/oracle/waits.csv` (`docs/timing.md`).
- Keep every `HW_...` and `DISK_...` macro when you rewrite a function. Under Watcom most of them are empty or plain, so
  `match.py` still reports a match without them, but the standalone game needs them. Example: `HW_NEAR` in
  `DrawTallTerrainColumn` (`0x67A82`); without it the game crashes when a ship has no picture yet.
- No `goto` (one exception: a shared exit that `docs/codegen.md`, Blocks, proves), no raw addresses, no `#pragma`, no casts that hide a wrong type, no names of the decompiler.
- One exception: a function that the original built without the stack check (interrupt handlers and what they call,
  `0x68045`-`0x68635`) stands between `#pragma off (check_stack)` and `#pragma on (check_stack)`.
- A function whose evidence is only `push 4; jmp` into another function is a real C function with the same body as
  that code (often empty). Write it; the joined unit folds it again.
- Inline assembly only where the original was hand-written, under `#ifdef __WATCOMC__`, with a C twin.

## Order of work

1. Change the source, starting from `code.asm`, not from `code.c`.
2. `tools/box python3 tools/match.py src/<area>/parts/<part>.c`. Fix `compile` first, then `operand`, then `code`.
   `--function 0xADDR --diff 120` shows one function.
3. For a difference that you cannot read from the diff: first `tools/box python3 tools/diagnose.py --function 0xADDR`, and
   for swapped registers or stack slots `tools/box python3 tools/trace.py 0xADDR --solve` (`docs/codegen.md`). Then try many
   forms at once with `tools/box python3 tools/batch.py FORMS.json`, 40 forms in one compile. For the last ties of registers
   and slots add `--whole`: it compiles each form alone at its place in the file, and only that score is exact. Forms and
   scripts go into `src/<area>/try/<part>/`; delete that folder at the end. A `}}` inside an alternative ends the block early.
4. `tools/box python3 tools/match.py --area game,library,miles --lint --write`. It writes the results files, and
   `tools/box python3 tools/progress.py` makes `docs/progress.md` from them.
5. `tools/box tools/check.sh`, because `match.py` does not see a lost macro of the standalone game.

## Hardware, handlers and interrupts

`platform/hw.h` comes in through the unit headers. Use `HW_IN`, `HW_OUT`, `HW_INT(n, &in, &out)`,
`HW_INTX(n, &in, &out, &sregs)`, `HW_SEGREAD(&sregs)`, `HW_HANDLER_OFFSET(f)` and `HW_HANDLER_SEGMENT(f)` for a
handler that goes into a register, `HW_GET_VECTOR(n)` and `HW_SET_VECTOR(n, f)` for `_dos_getvect` and
`_dos_setvect` with the type `HwVector`, and `HW_INTERRUPT` for `__interrupt __far` in a handler's definition.
`VGA_MEMORY`, `TEXT_MEMORY` (the text screen at `0xB8000`) and `HW_LINEAR(buffer)` (a buffer's address for DPMI or
int 10h) come from the same header. Under Watcom they expand to the plain calls, so they change no byte. `tests/pilot/mouse.c` shows the form.

## Assembly parts

A part of kind `miles-asm` was written in assembly. Its source is `src/miles/dos/<part>.asm` for NASM, and
`match.py` accepts it like a C file.

```nasm
        segment _TEXT public align=1 class=CODE use32

        ; GLOBAL: HST 0x00098B30
        extern g_mixFlags

; FUNCTION: HST 0x0007EEBB
        global MssClearBuildBuffer
MssClearBuildBuffer:
        push ebp
```

- One mark per function of `data/map/functions.csv`, each followed by its `global` label. Labels, buffers and
  tables have names that say what they are. No `sub_` or `L12345` names.
- Watcom is absent from these files, so no name has an underscore.
- NASM often picks the other of two encodings, such as `89 D8` where the original has `8B C3`, and it has no
  prefix to choose. Write such an instruction as `db` with the instruction in a comment.
- A comment block at the top says what the file does and which registers each routine takes. The portable build
  has C twins of these routines in `src/sound/mixer/` and `src/platform/port/`.

## Accuracy

The original's bugs stay. When the original reads a value that nothing set, frees what it must not, or skips a step,
the C does the same, and a comment says so. Never add a fix, a check or an initialisation that changes a byte.

## Library names

Call the C library as the original does (`rand`, `sprintf`, `fopen`, `open`, `read`, `delay`, `kbhit`): the portable
build maps these names later. `fgetc`, `fputc`, `open`, `read` and `close` on byte data need no `DISK_` macro.

## Results

`match` and `tail` are done. `code`, `operand` and `compile` are open. There is no "close enough", and never
change a mark, a name or a type only to silence the matcher.
