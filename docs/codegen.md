# Rules of Watcom's code generator

Which C form gives which code. Each rule here is a statement in `tests/pilot/codegen/*.c`, and
`tools/box python3 tools/match.py tests/pilot/codegen/*.c` compiles all of them with the original compilers and compares.
The ideas come from the source of Open Watcom (see [toolchain.md](toolchain.md)), which is seven years younger. Where the
old compiler differs, the old compiler counts. "2002" marks those places.

`tools/diagnose.py` names the pass that decides an open function. `tools/permute.py --climb` tries the forms of
`tools/forms.py`, which follow these rules.

## How to start

1. **Write the plainest C first.** Most open functions failed because the C still had a decompiler's locals: a pointer
   copied into a second one, a byte kept in `pixel`, a parameter copied for no reason. Use the parameters themselves, read
   `*src` again, and let the compiler keep the value.
2. **Then compare the shape:** arms, exits, and loops. The block order in the code is the order in the source.
3. **Then the values:** what is loaded twice in the original is written twice, or is volatile.
4. **Registers last.** When only registers differ, one value more or less, or another order of two statements, decides.
   Do not change the arithmetic for it.

What solved the last open functions, all of them by plainer C:

| Function | Difference | Cause in our C |
|---|---|---|
| `OfferEstate` `0x3E2DC` | BL against DH, 13 places | a parameter kept in `text[80]`; now the parameter itself and `char text[80]` |
| `ReceiveCommissionedShip` `0x4B02E` | `xor ah, dh` | `(port ^ g_commission.port) >> 8`; the source says `= 0`, and the compiler knows from the `==` that both registers are equal |
| `CheckUnchartedEventUnk` `0x19FE3` | CL against BH | `= uncharted` in the arm where it is 0; the source says `= 0` |
| `UpdateHostileShips` `0x18365` | 43 registers | locals that held a record's counter, and one `n` for two jobs |
| `UpdateStorm` `0x185F4` | ESI against EDX | a loop with its own counter; the source uses a variable that it has already |
| `UpdateTurn` `0x672CE` | 159 registers | one counter `i` for all seven loops; the source has two (`i` and `k`) and divides the loops |
| `RunLoadScreen` `0x63F62`, `OfferArtFromPerson` `0x3DB07` | AL against CL, 11 registers | two `return` in the loop; the source sets a result, leaves the loop with `break`, and returns once |
| `RunShipHail` `0x643E0` | order of blocks | three calls behind an `if`; the source has them at the end of both arms |
| `FireShipBattery` `0x2EF4E` | `lea` against `inc`, slots | `mapDx` for two distances and a local `rel`; the source has two more locals, and `dir = a; dir += b;` |
| `SpawnHostileShip` `0x4EC20` | three slots | a record's field inside a sum; the source holds it in `maxCrew` first |
| `GeneratePassengers` `0x605B5` | EBP against EDX far away | `k` for two jobs, `do` and `while` mixed; the source writes each kind of search in one way, with its own variable |
| `DefinePaletteRange` `0x6BE6F`, `DefinePaletteEntry` `0x6C089` | registers | two sums stored directly; the source builds both in one local pointer |
| `LoadLbm` `0x6B1F1`, `LoadPartialLbm` `0x6B48F` | registers | a counter `remaining` of its own; the source counts in `size`, which it uses again later |
| `DrawRecordsScreen` `0x5B4F4` | slots | a macro in braces; the source has `do { } while (0)` around it |
| `MssConfigureDigDriver` `0x748C0` | registers, `lea` against `add` | a local that every `case` sets; the source stores into the record, and has a `while` where we had `for` |
| `MssServiceSequences` `0x773F0` | two registers | a copy `slot` of a global, and `freeSlot` declared at the top; the source reads the global, and declares in the block |

## Blocks

Tests: `blocks.c`.

| C | Code |
|---|---|
| `for (...)` | jump to the test, body, step, test at the bottom, `jl` back |
| `while (c)`, and `for (;;)` with `if (!c) break;` first | test at the top, body, `jmp` back |
| `do ... while (c)` | body, test at the bottom, no jump to it |
| `if (c) A else B` | `A` first; `if (!c) B else A` puts `B` first |
| `if (c) { A; return; } B` | `A` first, also when `A` ends the function |
| `if (x > 5) return 1; return 0;` | no branch: `setg al; and eax, 0xff`, in either order |
| `a && b` and two nested `if` | the same |
| `switch` whose cases set a local that nothing reads | only the jump table, each entry at the code after it (`0x163AF`) |

2002: a `for` loop tests at the top there. In 9.5b and 10.0 the place of the test tells `for` from `while`.

- **Equal ends become one piece of code.** Writing the last statement once behind the arms, or in both arms, gives the
  same bytes, except for the scratch registers (below).
- **A jump into the middle of earlier code** is such an equal end: the source repeats those last statements in the later
  place. Write them twice. A loop that seems to jump back to one call in front of it is the same thing.
- **An exit that repeats a call** is an `else if`: `if (a) Run(); else if (b) Run();` ends in one `jmp Run`.
- **`if (p == NULL) return NULL;`** needs no code for the value: the compiler knows that EAX is zero.
- **A shared exit.** The compiler carries what the registers hold into a block only when the block has one entry
  (`ScoreDescendants`). After `kind = 2;` its own `return 2;` therefore copies or reuses the register of `kind`. When
  the original loads the constant again there and jumps back into an earlier `return 2;`, that block has two entries,
  so the source has one exit and a `goto` to it (`0x69609`, `0x697A1`). This is the only accepted `goto`: mark its
  label with `/* shared exit: why */`, which `tools/lint_source.py` asks for.

## Order

Tests: `order.c`.

- **The operand with more nodes is computed first.** A call comes before a variable on either side: `g + F()` and
  `F() + g` are the same.
- **Sums keep their grouping.** `a + b + c` adds from the left. `a + (b + c)` adds `b + c` first. `a + x + ((y << 8) + (y << 6))`
  computes the row offset first and adds it last, which is the form of most pixel addresses here. Without the inner
  parentheses the code is different.
- **Arguments** are computed from the last to the first.
- **A comparison** loads its left side. `g_x < g_y` and `g_y > g_x` differ.
- **A `char` stays a byte** against a constant from 0 to 127 and in `(c & 3) != 0`. A cast to `int`, or a negative
  constant, widens it first.

## Values

Tests: `values.c`.

- **An address that is used twice is computed once**, and a pointer in a global is then loaded once.
- **A volatile global is loaded for each use.** Then the scale moves into the address: `[edx + eax*4 + 8]` with `id * 9` in
  EAX. A cast to volatile does nothing. Only the declaration counts. `g_mouseSprites`, which the mouse handler shares, is
  volatile.
- **`x++`, `x += 1`, and `x = x + 1`** are the same for a global and for a field, also in 10.0. 2002: not the same.
- **`if (++x > 9)`** and `x++; if (x > 9)` are the same.
- **A `float` plus one:** `f++`, `f += 1`, and `f = 1 + f` give `fld1; fadd [f]`. With `1.0`, a double, the variable is
  loaded first: `fld [f]; fld1; faddp`.
- **`x >> 8` of an `unsigned short` that is used after `and eax, 0xffff`** was stored in an `unsigned short` local first:
  `row = acc >> 8;` in the pixel loops (`DrawTerrainColumn`, `0x67B14`). All three column functions have the same shape:
  `for (acc = 0, row = 0; ...)`, then `row`, then `offset = (row << 8) + (row << 6);`, then two uses of `offset`.
- **`int` from a signed `char` or `short` in memory** is a load from the address minus 3 or 2 and `sar 24` or `sar 16`. A
  volatile one is `movsx`. So `movsx` from a named global means volatile, a register, or a pointer without an offset.
- **After `*to = *from;`** it matters which one is read again. `return *from;` keeps `from` alive, so the byte cannot use
  its register. `return *to;` is the same as a local that holds the byte.

## Registers

Tests: `registers.c`.

- **Order of service.** The compiler serves the value with the most uses first. A use counts ten times more for each loop
  around it. The registers go out in the order EAX, EDX, EBX, ECX, ESI, EDI, EBP, and a value skips those that something
  else needs during its life. 2002: ECX before EBX.
- **A call** takes EAX and the registers of its arguments. A value that lives over the call gets another one.
- **A copy disappears** while neither name changes: `c = a;` with both unchanged gives one value. A copy whose source or
  target changes later is a second value, so `own = port;` makes a difference only in such a place.
- **Loop counters:** a function with several loops had `int i, j, k;`, and which loop uses which counter decides the
  registers of the whole function. In `UpdateTurn` 36 of the 64 ways to divide seven loops between two counters give the
  original, one counter for all of them does not, and a third counter does not. Try the division before anything else
  when only registers differ (rule `counter` in `tools/forms.py`, which `permute.py --climb` uses).
  The same holds for any local with two jobs, such as the map cell in `DrawSeaMinimap` (`0x38667`).
- **One variable for two jobs** is one value when it lives over a branch or a loop. Its uses add up, so it is served
  earlier and moves the others. When the original has two registers for it, the source has two variables, and the reverse.
- **The order of the declarations** decides only between values that tie. Three or more ties go through a sort that does
  not keep the order, so one value more or less can swap two others. `tools/permute.py --climb` tries all orders when
  nothing else is left.
- **Two values that tie, in the wrong order:** `tools/box python3 tools/trace.py 0xADDR --all --first "A,B"` calculates
  what lets A choose its register before B. `values of savings 8: -1 (90%)` means one value of savings 8 fewer, at 90% of
  all places. Look for a source form that makes one temporary fewer, and check it with the same command.

## Scratch registers

Tests: `scratch.c`.

An operation on memory is first written as load, operation, store with a scratch register, and folded back into
`inc dword ptr [x]` later. The scratch register goes round: **EDX, EBX, ECX, ESI, EDI, EBP, EAX**, without those in use. It
starts again in each function. What is folded back has still moved the ring:

| Moves the ring of the dwords | Does not move it |
|---|---|
| `x++`, `x += c`, `x = -x` on an `int` in memory | the same on a `char` or `short`, which have their own rings |
| `if (x == 5)`, `if (x)`, `if (a < x)` with `x` in memory | a plain load or copy |
| `x = 7;`, `f = 1.0;`, `list[i] = 7;` | `p->a = 7;` through a pointer |
| each of two equal statements in two arms | |

The bytes have the ring **AH, DL, DH, BL, BH, CL, CH, AL**. A comparison, a constant, and `++` on a `char` in memory each
move it one step, a `short`, an `int`, and a `char` that becomes an `int` do not. Equal statements that become one piece
of code count twice here too. An example: a `= 0` through CL where ours has BH says that the source has one byte operation
more before it. `tools/diagnose.py` counts this and names the two instructions between which it is.

So a wrong scratch register (often `xor edx, edx` before a store, a pushed global, or a constant for several stores)
says that an **earlier** statement is written differently: one statement in both arms or once behind them, a comparison
more or less, or a field through a pointer instead of a global array.

## Calls

Tests: `calls.c`. The original declares a function of another file without its parameters, or not at all. This decides
the code of most calls:

| The caller sees | Argument | Result |
|---|---|---|
| the definition further up in its own file | an `int` for a `char` parameter is narrowed: `cbw; cwde` or `movsx` | a `char` result is tested in AL |
| `char F();`, because the definition stands further down | the value goes as it is | tested in AL |
| nothing: the function is in another file | the value goes as it is | the type is `int`: `cmp eax, 1` |

- The headers do this: `ARGS((...))` is empty under Watcom, and a function with a `char` result is declared only inside
  its own file (`FILE_...`, which `tools/join.py` defines). So write a plain call. Never cast a function, and never
  declare one a second time.
- **A result that is tested in AL although the function is in another file** was stored in a `char` variable first:
  `loaded = RunLoadScreen(); if (loaded == 1)`.
- **`mov eax, [x - 3]; sar eax, 24` is a plain `char`** that lies in memory and becomes an `int`: a global, a record field,
  or a local without a register. `sar eax, 16` from `x - 2` is a `short`. With a register it is `movsx`. Write the
  variable. A pointer cast that reads the dword forces the variable into memory and hides the real problem.

## Records

What the save game writes in one piece (`SaveGame`, `0x623C8`) was one variable: `g_player`, `g_commission`,
`g_encounter`, `g_goodTotals`, `g_portRecordsUnk`, `g_goodAvgPrice`. Watcom puts loose globals at their natural alignment, so
an `int` at an odd address of the uninitialized data is always a field. An index that starts in front of an array is an
item number with a base: `g_player.mastDamage[item - 36]`.

## Slots

Tests: `registers.c`.

- **Do not guess at slots: `tools/box python3 tools/trace.py 0xADDR --solve` calculates them.** It lists every value of the
  function with its savings, as the compiler itself has them (a copy of 9.5b with a hook), and says which change of that
  list gives the original's slots:
  - `temporaries of 4 bytes: -8 (48%)` means that our source makes 8 temporaries too many. Look for an expression that we
    write out and the source holds in a local, or for a cast or a copy that is not there. `+2 (97%)` means two too few:
    an expression that the source writes out again, or a statement that stands in two arms.
  - `another order of their savings` means that a variable has the wrong number of uses. The list shows the savings of
    each: a use counts 1, ten times more for each loop around it. When `pause` must come before `roundResult`, `pause` has
    more uses in the source or `roundResult` fewer: one variable for two jobs, or a flag that is set or tested elsewhere.
  - `--body FILE` traces another body, such as a `best.c` of `permute.py`. `--all` also lists the temporaries.
  - The same list explains registers: they go out in the order of service, and `=` marks a tie, which the number of
    values decides.
  - The input of the sort is: the variables by savings, then the temporaries, the last one first. Its result was compared
    with the compiler's own order in nine functions with up to 356 values: equal in all of them.
- **A local that is used in more than one basic block stands near the head of the sort's input, one that is used in a
  single block stands among the temporaries.** So a border between blocks moves its slot, also when it leaves no code:
  `do { ... } while (0)`, as in a macro, is such a border. In `0x5B4F4` only this form of the drawing macro gives the slot
  of `income`, and braces or no braces do not.
- `x = a / b * c;` in two statements (`x = a / b; x *= c;`) often gives the same instructions with fewer temporaries, so it
  moves other slots. The same holds for `x += y` against `x = x + y`, and for a sum that is built in two steps.
- The declarations of a block come later in the input than those of the function: declare a variable where it is used.
- Larger objects lie lower. Equal sizes lie in the order of the declarations, the first one highest. With more locals the
  sort can swap equal sizes: it is a Shell sort over all temporaries, also those of the compiler (`bld/cg/c/temps.c`,
  `sortlist.c`), and it does not keep the order of ties. So two swapped slots often mean one temporary more or fewer
  somewhere. In `RunLoadScreen` (`0x63F62`) all 120 orders of the declarations gave the same code, and the right shape of
  the loop put both slots in place.
- A local that nothing uses takes no slot. A local in memory whose value the original has in a register, or the reverse,
  shows as another frame size.
- A parameter that must lie in memory is pushed (`push eax`) when its store is the first instruction of the function.

## Data in the code

- The start value of a local array, and a `static const` table, stand in the code in front of the function. They stay there
  when nothing reads them, as `g_table3237FUnk` (`0x3237F`) shows.
- `__chp` (`0x71394`, behind each cast from `double` to `int`) pushes the x87 control word `0x127F` and a copy with the bits
  for rounding, `0x1F7F`. A later function that reads a local before it sets it can find one of them on the stack
  (`UpdateCrewTurn`, `tests/replays/no-water.md`).

## Memory of the compiler

The front end keeps declarations in segments of 64 KB. When a segment ends inside a long function, the compiler closes the
basic block there, and one more value counts as used in two blocks. The code stays the same up to ties. So what stands in
front of a function, also in the headers, can decide its registers:

- `DrawRecordsScreen` (`0x5B4F4`, 886 values) showed it. While `RunAutoCombat` in front of it in the same file was still
  wrong, it matched only with extra `extern int` lines in front of the file. With the right source of its neighbour it
  matches without any. So when a long function has only ties left, look at the functions in front of it first.
- No other function of the game changed with such lines.
- Watcom 9.5b can give other slots for a file that is named by a relative path (`0x52BF9`). The compile server and
  `trace.py` use full paths.

## Miles

Tests: `miles.c`. Watcom 10.0 follows the same rules without `-j`: a plain `char` is unsigned (`and eax, 0xff`). With
`-oaxt` (`m7430F` and `m762A0`) a `for` and a `while` give the same loop, with the first test in front of it, and the
instructions are scheduled.
