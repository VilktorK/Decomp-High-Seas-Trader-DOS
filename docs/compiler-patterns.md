# What Watcom 9.5 makes of which source

Compiler release and flags are in `data/flags.csv`:

| Area | Release | Flags |
|---|---|---|
| game, library | 9.5b | `-5r -zp1 -j` (no `-ox`: stack checks stay on) |
| miles | 10.0 | `-4r -s -zp4` (`docs/miles-patterns.md`) |
| units `m7430F` and `m762A0` (Miles core) | 10.0 | `-4r -s -oaxt -oe -zp4`: optimised, functions at multiples of 16 |

9.5a and 9.5c give the same bytes as 9.5b on the pilot functions; 9.5 fails two of them. The pilots do not tell `-4r` from
`-5r`: over all 89 game and library files, `-5r` matched 19 functions more and lost none, so judge flags on many files. 9.5b is the release of
the runtime in the exe. The pilots are `tests/pilot/*.c` and `tests/miles/api.c`.

## Locals and the stack

- **Declaration order decides the stack slots.** `float factor; int roll;` and `int roll; float factor;` give
  different code. When the slots of your locals are swapped, swap the declarations.
- **A larger `sub esp` in the original means one more local.** An `int` that only holds a value before a float
  conversion is a real local: `roll = RandomBelow(21) + 90; factor = roll * 0.01;`.
- A local declared inside a loop body (`int level;` in each of five loops) takes its own frame slot: the frame of
  DrawPlayerShipStatus became `sub esp, 0x1d8` against the original's `0x1d0`. Keep one function-scope local there.
- The frame size in `push <n>; call __CHK` counts all locals and saved registers. It is a quick check.
- Registers: when two locals sit in swapped registers, move their declarations. `char *p = ...;` declared before
  the loop counters took EDI in `FadeOut`, declared after them it did not.

- **A user `int` for a `(int)` conversion adds a stack slot (FireShipBattery 0x2EF4E, FireCannonBattery 0x2E553; two proofs).**
  The original stores the `fistp` result through Watcom's own temporary (the 0x14 slot in both), not through a user local.
  `temp = (int)x; y = temp / 30;` and `temp = (int)(...); field = temp;` take one slot more than the original, so the frame is
  one dword too large. Write the conversion where it is used: `y = (int)x / 30;` and `field = (int)(...);`. A switch value
  that the original keeps in EAX is a separate local (FireCannonBattery's `sound`). Measured: frame 0x40 to 0x3c and 0x34
  to 0x30 in the two functions.

## Expressions

- `cmp ...; sete al; and eax, 0xff; jne` is a comparison whose value is used: `if (!(found = (x == 0xFFFF)))`.
  A plain `if (x != 0xFFFF)` gives `je`.
- `mov edx, cs` with a code address is a far pointer: `FP_OFF(Handler)`, `FP_SEG(Handler)`.
- `xor edx, edx; div` is an unsigned division: one operand is `unsigned`.
- **The term with `* 2` comes first when the plain term is loaded into its own register.** `sailorCount * 2 + apprenticeCount +
  (soldierCount + 2)` gives `mov edx, [apprentice]; add edx, eax` with the sum in EDX (ReplaceLostShip, 0x55613). With
  `apprenticeCount` first Watcom writes `add eax, [apprentice]`.
- `cmp word ptr [local], n` with `inc dword ptr [local]` is a `short` loop counter.
- A `volatile` variable is read again after each write: `inc dword ptr [x]; cmp dword ptr [x], 100`. `++x` and
  `x++` differ for volatile variables.
- `_disable()` and `_enable()` are calls (`cli`, `sti`), `delay()` is a call. The compiler does not inline
  library functions.

## Endings shared by functions

Watcom merges equal endings of functions of one file: `jmp` into another function.

An exit that jumps to a shared ending is decided by the file, not by the function. Watcom uses the first identical epilogue
earlier in the object. When a function's body is right and only such a jump differs, the cause is a register that another
function of the file saves (PlotCourse, 0x2AFAE).

## The Miles library

- Functions without arguments save `ebx`, `ecx`, `edx`: they use the default register convention.
- A function that the code calls with `add esp, n` afterwards is `__cdecl`. It saves no `ecx` or `edx`.

## Patterns the pilots proved

Each item names the function where it was matched. The pilot files are `src/game/parts/p31CCE.c`,
`src/game/parts/p10B8B.c` and `src/library/parts/p68664.c`.

### Row offsets and screen memory

- `y * 320` is not what Watcom 9.5b emits here: it gives `(y * 5) << 6`. The original computes
  `(y << 8) + (y << 6)`, with the row offset first and the base pointer added last (CopySurfaceRectToScreen):

  ```c
  src = surface + surfaceX + ((surfaceY << 8) + (surfaceY << 6));
  dst = VGA_MEMORY + screenX + ((screenY << 8) + (screenY << 6));
  ```
- A pixel: `offset = (y << 8) + (y << 6); pixels = VGA_MEMORY + x; pixels[offset] = color;` (PutScreenPixel).
  In one expression, `VGA_MEMORY[x + offset]`, Watcom folds 0xA0000 into the displacement; the original does not.

### Values the original leaves unset

- `CopyPackedRectToSurface` with `clip == (Rect *)-1` never computes the destination: the copy writes to whatever
  `edi` held on entry. Compute the destination only in the clip branch, after the default-clip substitution:

  ```c
  if (clip != (Rect *)-1) {
      if (clip == NULL)
          clip = &g_defaultClipRect;
      dst = surface + x + ((y << 8) + (y << 6));
  ```
  A comment says that the bytes read an unset value on purpose.

- A caller or an earlier call can leave the value that a function reads unset. `HW_LEFT` gives it to the portable build
  and adds nothing under Watcom (`ticks` in `SailRoute`, `total` in `UpdateCrewTurn`, the clip names in
  `OfferArtFromPerson`).

### Floating point

- `atan2(y, x)` loads `x` first and `y` last, then calls `if@datan2`. An extra `fxch st(1)` before the call, or the two
  `fld` in the other order, means that the arguments are swapped in the C (`UpdateShipEngagement` 0x51609,
  `SimulateShipEncounters` 0x17D8E and 0x17F39).
- `factor = roll * 0.01` that is used from the x87 register is not rounded to `float`, even when a `fst dword` stores a
  copy. The portable build needs a `double` there (`RaiseEstatePricesUnk` 0x11A2A).
- GCC with `-fexcess-precision=standard` keeps an `f` literal at full precision when it folds it with other constants:
  `1.0 - 0.2f` is not Watcom's value. Write `(float)0.2` (`UpdateCrewTurn` 0x5F6F1).

### Types and returns

- A narrow return of a value read from memory is `mov al`; an `int` return of it is `movsx eax, byte ptr` (GetScreenPixel).
- A byte read zero-extended (`xor edx, edx; mov dl, [...]`) makes the variable `unsigned char`; a sign-extended read
  (`movsx`) makes it `char` (FadeOutPalette, GetScreenPixel).
- A float accumulator with a double step, `tons += g / 10.0;`, goes through an 8-byte temporary at [esp]
  (CalcSupplyTons). `tons = 1.0 + tons;` and `tons = g / 10.0 + tons;` do not match.
- `total = (int)tons; return total;` matches the original frame; `return (int)tons;` does not.

### Locals and loops

- A later declaration takes the lower stack slot: `int port; float factor; int roll;` puts `roll` at [esp]
  (ResetPortGoods).
- A zero fill of an `int` array, `for (i = 0; i < 25; i++) a[i] = 0;`, is `xor edx, edx; mov ecx, 25; call __stosd`.
  `memset(p, 0, n)` is `mov ebx, n; call memset_` (LoadSoundConfig, RunGame).
- A `for` with a constant start has no entry test: the test is at the bottom. A `for` with a computed start
  (`y = centreY - 2`) jumps to the test first. A bottom-tested loop with no entry test is
  `do { } while (start < length);` (WritePcxScanLine): a `while` is 6 bytes off.
- Duplicated loops share one counter: LoadSeaMap uses `int i` in EDI in all four loops.
- A loop that shifts a list by one (`g[i] = g[i + 1]`) is a `for` on its own index, with the copy `next = i + 1;` stored as the
  first statement of the inner 3-loop, and `i = next` as the step. A `while` with `next = offer + 1` before the inner loops
  gives other offsets (RunBuyShipScreen, 0x4A489, purchase loop; one proof, the loop bytes match).
- A store and then a compare of the same global is forwarded: `g[1].portIndex = v; while (g[1].portIndex == 27)`
  reuses AL, while the original reloads into DL. Write the first assignment before the loop and store inside it
  (PlaceTavernPeople).
- `anyDone = 0;` comes before the tests of `g_digitalOff` and `g_soundReady`, and each test is its own `if`. With `||`
  Watcom loads the byte into AH (PlaySoundEffect).
- A pointer global passed as a stack argument, written straight into the call (`CopySurfaceRect(..., g_drawSurface, 0, 125)`),
  is loaded after the constant pushes into EBP: `push 0x7d; push 0; mov ebp, [g]; push ebp`, and EBP is saved in the prologue.
  A local assigned one statement before the call (`surfaceUnk = g_drawSurface;`) loads into EAX before the pushes and
  drops `push ebp` (SailRoute, 0x1B58B, one proof).
- A zeroed `char` global takes whichever byte register is free (`xor ah, ah`, `xor ch, ch`); the choice follows the
  statements around it.

### Switches and shared bodies

- A dense `switch` puts its `dd` table right before the function, with up to 3 bytes of padding before it. A table
  that starts at 1 needs `case 0: break;` written out (RunGame: the IRQ, port and driver tables).
- `case 1: case 28: case 36:` with one body and `case 12: ... case 15:` with another compile to a compare tree with
  each body once. An `if` chain with `&&` and `||` gives a different layout (PlaySoundEffect).

### Calls and library names

- `isalpha`, `isdigit` and `tolower` are macros in `<ctype.h>`: write `(isalpha)(c)` to call `isalpha_`. Without the
  parentheses the frame grows by 4 bytes (ReadTextInput).
- `open` is variadic, so its arguments go on the stack (`open_`). `read` and `close` take registers. Keep the `...`
  in the declaration: `int open(const char *name, int mode, ...);`.
- `free(p - 0x2A)` is `lea eax, [ebx - 0x2a]; call free_`.
- `exit(0)` as the last statement of an if-branch is `xor eax, eax; jmp exit_`, a tail jump (LoadSoundConfig).
- `_disable()`, `_enable()` and `delay()` are calls, not inline code.
- A struct copy such as `g[1] = g[0];` (60 bytes) is `rep movsd` with ECX = 15. The original copies field by field, so
  write each field (RollYearLedger).
- The slot of each `union REGS` local follows its use, not only its declaration order. `in, out` matches in
  ShutdownGraphics and `out, in` with `struct SREGS sregs` matches in InitMouse. The rule is not known.
- The mouse handler is `__far __loadds` (`HW_MOUSE_CALLBACK`): the mouse driver calls it. The `__interrupt __far` form gave
  different bytes for `FP_OFF(HandleMouseEvent)` (InitMouse).

## Shared calls at the end of branches (RunCabinLogMenu, 0x2CF5E)

- Each branch of an `if` / `else if` chain that calls the same function at its end, with a different constant argument
  (`ShowTradingLogPage(0, 0)` ... `ShowTradingLogPage(4, 0)`), is compiled by Watcom into one shared call: each branch
  keeps `mov eax, n; jmp` and the common `xor edx, edx; call ...; jmp top` is emitted once, after the first branch. The
  original has exactly that layout. Proven on the frame, the mouse test and branches 1 to 4 (bytes 0x2CF5E to 0x2D1BF).
- The same code written with a local that holds the constant (`int page = ...; ShowTradingLogPage(page, 0)` after the
  chain) does not match: the local gets a stack slot (`sub esp, 4`, frame 0x2c against 0x28). `register` does not
  change that, and neither does declaring the local in the loop body.
- In RunCabinLogMenu (0x2CF5E) the layout of branch 5 depends on the last `else`: `else { g_buttonHeld = 1; continue; }` gives Watcom the
  body 5 out of line (`je` to it, first difference 0x2D1C0), while `else { g_buttonHeld = 1; }` with the loop's end as
  the jump back gives the original's layout. No `int page` local: each branch calls `ShowTradingLogPage(n, 0)`.
