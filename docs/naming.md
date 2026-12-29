# Names

The names are our own. The exe holds no symbols for the game. One original file name is known: `animbldr.c`,
which an assert prints. All parts follow these rules, so that they read like one program.

The names are in `data/symbols/`, with a signature and a note each, and the headers in `src/` declare them.

## Finding out what a name means

`build/evidence/<part>/code.asm` holds the instructions, which are the truth, and `info.txt` the functions, callers,
callees, strings, and every variable with the width of each access. To learn what a variable or a callee means, read the
`code.asm` of the callers and callees too. `data/map/functions.csv` gives the part of any address.

Game code passes arguments in EAX, EDX, EBX, ECX, then on the stack; the callee removes the stack arguments.
`__CHK` is the compiler's stack check, not part of the program. The Miles library (`m*` units) passes all
arguments on the stack.

## Form

- Functions: PascalCase, a verb first: `LoadPortData`, `DrawShipStatus`, `IsCrewMutinous`.
- Variables: `g_` and camelCase: `g_shipTable`, `g_currentPort`, `g_windDirection`.
- Fields and parameters: camelCase: `maxSpeed`, `crewCount`.
- Record types: PascalCase singular: `Ship`, `Port`, `Good`, `Passenger`, `CrewMember`, `Chart`, `Weather`,
  `Combat`, `Sprite`.
- An unclear purpose ends in `Unk`: `UpdateCargoUnk`, `g_value97210Unk`. A guess without `Unk` is a defect.
- Two names must not be equal. Make a name specific: `DrawBankScreen`, not `DrawScreen`.
- Use one word for one thing: ship, port, good (cargo type), chart, crew, morale, rations, helmsman, passenger,
  estate, gold, cannon, sail, hull, wind, storm, rocks.

## Types

`char` is signed. Use `unsigned char` or `unsigned short` only where the code zero-extends or compares unsigned
(`movzx`, `ja`, `jb`). A parameter is `char` or `short` where the callers or the function sign-extend it. Records are
packed to 1 byte. No `long`. Pointers are never `int`.

## The Miles library

It logs each public call with its real name, such as `AIL_startup()`, in strings of the code. Use these names for
the public functions. Internal functions of the library start with `Mss`.
