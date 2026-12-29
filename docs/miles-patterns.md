# Source patterns of the Miles library

`docs/compiler-patterns.md` and `docs/source.md` hold too. The library was built with Watcom 10.0, most files without the
optimizer and two of them with it; the flags stand in the section "The compiler is Watcom 10.0, not 9.5".

## Calls and conventions

- The public `AIL_` functions are `__cdecl`: arguments on the stack, the caller removes them.
- A function without arguments that saves ebx, ecx and edx uses the default convention: declare it without `__cdecl` (MssLockLogMemory, MssWriteLogPrefix, MssUnlockLogMemory, MssLockDigMemory). The other lock and unlock pairs are the same: MssLockLibraryMemory, MssUnlockDigMemory, MssLockSampleCode, MssUnlockSampleCode, MssLockSequenceMemory, MssUnlockDriverMemory, MssLockSynthMemory and MssUnlockSynthMemory save ebx, ecx and edx.
- A `__cdecl` function without arguments saves neither ecx nor edx (MssAdvanceLogClock uses ebx and edx and pushes nothing).
- A `__cdecl` function with arguments may use ebx without saving it (MssCountPlayingSamples saves esi only; MssAllocateSample saves esi and edi).
- A `__cdecl` function whose whole body is one call compiles to `jmp` to that call (MssLockTimerCallbacks, MssGetInterruptDepth).
- A timer callback receives the timer's user value as its one argument (the interrupt pushes it, p730F4 at 0x731B5).
- `AIL_set_timer_user` stores a pointer as the user value. `ail.h` declares it as a number (`TimerUser`), so the parts that
  pass a record use `AIL_register_timer_ptr` and `AIL_set_timer_user_ptr` of `miles.h`.
- Watcom rejects a pointer for an int parameter of a prototype (E1071); an int for a pointer is a warning (W113).
- `strcpy(g_errorMessage, "literal")` is inlined as `rep movsd`, `movsw`, `movsb`, with the terminating NUL.
- A struct copy of six ints is inlined as `rep movsd` with ecx = 6; a `memcpy` call is not inlined (`memcpy_`).
  A `memcpy` of `sizeof(int[6])` written as a memcpy is inlined in another form (`mov ecx, 0x18`, `movsd`, `repne movsb`), so
  the io blocks of p74310 are copied as `*(DriverIo *)dst = *(DriverIo *)src` (MssCreateDigDriver 0x74EF0 checked this).
- The stack slots of several locals did not follow declaration order, type or block scope in MssCreateDigDriver (0x74EF0):
  three address-taken locals matched with `linear`, `farPointer`, `selector` declared in that order; four scalar locals did not.

## Log functions (macros in miles.h)

- A public log function is `MSS_API_ENTER(logged)`, its line when `logged`, the work, `MSS_API_RESULT(format, value)` when it has a result, then `MSS_API_LEAVE()`.
- The result line is indented: 14 spaces and one 0xFA byte per level below the first; both loops keep their counter in EDX.
- The four clock counters are `volatile int`: each write is read back at once (`inc dword ptr`, then `cmp dword ptr`).
- `g_startTime[24] = 0` is one byte store into the 26-byte `g_startTime`, not a variable of its own.

## DIG driver records (p74310)

- In DigDriver, `dmaSelector` is at +0x24 and `dmaLinear` at +0x28: the free call pushes +0x28 as the linear address.
- DigDriver `rate`, `mode`, `samplesPerBlock` and `framesPerBlock` are ints (dword stores and loads at +0x14, +0x18, +0x44, +0x48).
- The mode table is 16 flag bytes, then 14-byte entries at +0x10; under -zp4 the int at entry offset 0xA is four bytes read with `*(int *)`.
- The driver's real-mode far pointers (segment in the high word) are read through `MSS_DRIVER_FAR(driver, far)`, and linear
  addresses through `MSS_DRIVER_LINEAR(driver, address)`. Under Watcom they are the original's `segment * 16 + offset`; in the
  standalone build they are the place in the driver's image. The order of the two terms counts: `MSS_FAR_LINEAR` has the
  segment first, and MssCreateMdiDriver (0x77C50) needs the offset first in one place.
- A switch of four cases on 0 to 3 with no default is a jump table of absolute addresses in front of the function (`dd 74971`); the map gives it kind `table` (the matcher needs that kind to skip the entries). Each `case` label needs its own body, or Watcom makes a compare tree (MssGetMinimumBufferSize, p75680).
- Watcom puts a never-taken `je` after `if (dig->dmaPlaying != 0) { ... }` in MssShutdownDigDriver (cause not identified).
- A call that returns its result in regs takes NULL as the input block and `&regs` as the output block:
  `AIL_call_driver(driver, 0x301, NULL, &regs)` (MssCreateDigDriver 0x74EF0). `&regs, 0` reads `regs` from a call that never
  writes it.
- The mode and block far pointers returned in regs (dx:ax, cx:bx) are read as `(segment << 4) + offset`:
  `MSS_DRIVER_LINEAR(dig->driver, (regs.dx << 4) + regs.ax)`.
- `switch (g_digRateSettingUnk)` with a default that reads the global once into a local `setting`, the rate in a `rate`
  local stored after the switch, and `abs()` from `<stdlib.h>`, gives MssConfigureDigDriver (0x748C0) the frame 0x28 and
  its exact size of 1149 bytes. A `distance` local with the negation written out gives frame 0x2c.

## Records under -zp4

- `-zp4` aligns each field to its own size up to 4. A dword at an odd offset is moved up by Watcom, so a field cannot be declared there: the bytes are read as a view, `*(unsigned int *)&image->savedVectorOffset` at +0x36 (p73B5E), `*(int *)dig->modeTable->entries[mode].flags` (p74310). Declare the field where it is aligned (`int ticksUntilNext` at +0x2C), and keep the view only for the odd ones.
- A `char *` field read as a byte is zero-extended only through `unsigned char *`: keep the type the code reads with (MssReadVarLen takes `unsigned char **`; the RBRN and TIMB chunks are `char *`).

## Shared log endings

- A result line prints `Result = %d` for an `int`, `%u` for an `unsigned int` and `0x%X` for a pointer. A void function with one, two or three arguments ends with `add esp, 4`, `add esp, 8` or `add esp, 0xc`, then the shared `dec` and the pops (p6C8C2 and p6F017 list the tails of the unit).
- Watcom keeps one copy of an identical ending inside one object and jumps to it. A jump from a result gate into the epilogue
  of a function far away is `0F 84` (six bytes).

## Assembly marks and encodings (p730F4, p7CF20, p7EC28)

- The matcher pairs a `; FUNCTION:` mark with the next `global` or label line: put the mark directly above `global Name`, and any explanatory comment above the mark. A mark above a comment line that is followed by `push` names the wrong symbol.
- A routine that is a map row of its own needs the mark and a `global` directive even when its label is only used in the same file.
- NASM 2.16.01 writes `xor ebp, ebp` as `31 ED` and `adc ebp, ebp` as `11 ED`; Watcom writes `33 ED` and `13 ED`. The same holds for `xchg ah, al` (86 E0 against 86 C4), `mov dl, ah` (88 E2 against 8A D4) and `mov al, dh`. Write each as `db` with the instruction in a comment.
- A family of routines that differ in flags is one macro with `%if` per flag: `%assign` with a comparison gives -1 for true, so `(%3 == 0) & (%5 == 0)` is a usable `%if` flag (p7CF20, 132 routines).
- A table of code addresses is `dd label` per entry; its fixups match the original's absolute sites. It is a map row of kind `table` in front of the routines.

## Assembly (src/miles/dos/*.asm, NASM 2.16.01)

- `{load}` and `{store}` are not accepted: write the instruction with `db` and a comment.
- Watcom codes register-to-register moves and ALU operations in the load form (8B, 03, 2B, 3B, 8A); NASM uses the store form (89, 01, 29, 39): `mov ebp, esp` is `8B EC`.
- `mov ss, ax` is `66 8E D0` (`o16 mov ss, ax`); `mov ss, eax` has no prefix; `mov [mem], ds` is `66 8C 1D`.
- A `cs:` override follows the 66 prefix: write `db 0x66` before `mov ds, [cs:x]`.
- `pushf` in a 32-bit file is `66 9C`; `pushfd` is `9C`.
- A conditional jump over more than 127 bytes is `0F 8x rel32`: write `ja near Label`.
- `segment ... align=1` writes no padding; a padding row of the map is a `db` line.
- A local label inside a map span has no public symbol; its address resolves through the public label before it.
- `pushad` = 60, `popad` = 61, `iretd` = CF, `retf` = CB, `o16 retf` = 66 CB.
- Bytes behind a `ret` inside a span are not in `code.asm` for every part; read them from the exe.

## The compiler is Watcom 10.0, not 9.5

The Miles library was built with Watcom 10.0 (`data/flags.csv`). It loads the register arguments of library calls from
last to first, which no 9.5 release does. Findings and notes that were made under 9.5b do not hold.

The core is four source files with their own settings, found by compiling every open function under every setting:

| Unit | Range | Flags |
|---|---|---|
| m7430F | 0x7430F to 0x75C78 | `-4r -s -oaxt -oe -zp4` |
| m75C78 | 0x75C78 to 0x762A0 | `-4r -s -zp4` (no optimizer) |
| m762A0 | 0x762A0 to 0x79764 | `-4r -s -oaxt -oe -zp4` |
| m79764 | 0x79764 to the end | `-4r -s -zp4` (no optimizer) |

A function that was tuned under the wrong setting has a source form that is wrong now: rewrite it the plain way.

## Optimised units: small functions are expanded in line (m762A0, `-oe`)

`m762A0` was built with `-oe`: a call of a small function of the same file is replaced by its body.

- **Write the call.** An expanded call shows as copies of the arguments in other registers or slots, as locals that the
  function does not seem to need, and as the same block of code in several functions. `MssSendSysexMessage` (`0x793E0`)
  is `MssSendMidiBlock(driver, sysexMessage, length);` between two changes of `holdCount`: the memmove and the three
  copies in it are the body and the parameters of `MssSendMidiBlock`.
- **Calls inside an expanded function stay calls.** `MssSendMidiBlock` itself (`0x76570`) has two expanded
  `MssFlushMidiBuffer`. In `MssSendSysexMessage` the same two are real calls.
- `MssFindXmidSequence` (`0x766A0`) calls `MssByteSwap32`, and `MssQueueMidiMessage` (`0x76450`) calls
  `MssGetMidiMessageSize` and `MssFlushMidiBuffer`.
- A walking pointer that is the parameter itself (`data = data + offset`) gives the original's prologue order. A copy
  `chunk = data` loads the count first.

## Optimiser switch -oa (units m7430F and m762A0)

Relaxed aliasing (`-oa`) lets Watcom keep a global in a register across a store through a pointer, so the load of a global can come before a copy that the source writes after it. With `-oxt` alone the load comes after the copy.

- MssSetDigIoEnvironment (0x74D40): the original loads `g_digSetupModeUnk` before the `rep movsd`. Of the valid switches only `-oa` gives that. Watcom 10 rejects `-ob`, `-oh` and `-oi+` with E1074.
- MssDigTimerCallback (0x746D0): the entry load `mov esi, [g_digSamplesLeft]` is there only with `-oa`.
- The units without the optimiser (`-4r -s -zp4`) do not change with `-oa`, and `-oaxt` breaks them.
- The calling convention is `-4r`: `-3r` breaks functions of p75C78 and p10018, and `-5r` gives the same code as `-4r` there.

## Tests

- `tests/miles/api.c` holds three matched functions of the API log code, with `volatile` clock counters.

## Without the optimizer: no temporaries, repeated expressions

Under `-4r -s -zp4` Watcom 10.0 keeps a value in a register across a branch and reuses the flags of an earlier compare.
A minimum and a maximum written on the same condition give one `cmp` and two `jae`:

```c
low = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(start) : HW_LINEAR(end);
high = HW_LINEAR(start) < HW_LINEAR(end) ? HW_LINEAR(end) : HW_LINEAR(start);
```

Proven on MssLockLinearRange 0x10172 and MssUnlockLinearRange 0x101DB. Temporaries that hold the two converted values
(`first`, `last`), and `if`/`else` forms, do not match. When a register differs, first remove locals that only name a
subexpression.

A table slot that a case indexes with a constant (`channelPatch[9]`) where the original indexes with the channel variable
changes the code before the switch: the `synth + channel * 4` base is kept in a register from before the tree only with
`channelPatch[channel]` (MssHandleSynthEvent 0x79B09). A value read twice from an array in one condition
(`if (a[i] <= best) { best = a[i]; voice = i; }`) matched there, where a local `serial = a[i]` did not.

The same holds for parameters: a parameter takes its new value instead of a local copy, as in
`buffer = buffer != NULL ? buffer : (*g_mallocFunc)(length);` (MssLoadFile 0x10824).

A local returned from each branch: `return end;` in the memcpy branch and again in the read branch, with no tail return,
matched MssReadBlock 0x10018. The single tail return of the same local gave the parameter offset another
register, three bytes short. Each form tried after it (sums, `register` on a parameter, unsigned or `char *` parameter
types, local copies, inverted branch) left the registers as they were. Where a register differs, try the returns first.

A clamp that only feeds a call is a ternary in the argument, not an `if` on the parameter: `memmove(dst, src,
length > 0x200 ? 0x200 : length)` keeps the clamped value in the length register (MssSendMidiBlock 0x76570). A counter that is
stored and then tested is `if (++driver->field > 0)`: a local `count` takes the register the original gives to a later
temporary. The stack slots of two `DriverRegs` records follow that counter form as well as the declaration order.

A loop whose body is an `if` with a call has a join before its step that the original pads to 16 bytes with `mov eax, eax`
(or the `lea`/`nop` pads). A `for` with the step in its header does not get that pad; the same statements with the test at
the top of a `while`, `channel = 0; while (channel < 16) { if (...) call; channel++; walk++; }`, matches (MssApplyChannelVolumes
0x773B0). A `do-while` with the same statements does not. The cause is not established.

A local that is assigned a call's result and then tested keeps that result in the call's return register:
`kind = strnicmp(fileImage, "Creative", 8); if (kind != 0) { ...; kind = 1; }` gives `je` straight to the switch's
`test eax, eax` with eax = 0, and no store of a constant. `if (strnicmp(...) == 0) kind = 0; else ...` puts `kind` in
another register, and then the error `return 0` values do not share one `xor eax, eax` tail (MssSetSampleFile 0x76176).

A function that ends with a `jmp` into another function's epilogue (MssDestroyWaveSynth 0x7A0C4 into the tail of
MssHandleSynthEvent, `add esp, 8; pop ebp; pop edi; pop esi; ret` at 0x79EF6) needs that epilogue to be the same bytes in
our object: Watcom merges identical endings only. The frame of the other function is the first thing to check: with too many
locals in MssHandleSynthEvent its `sub esp` was larger, and MssDestroyWaveSynth had no ending to jump to.

When the original loads the switch value before a second local, the switch takes a local for that value: `kind = status
& 0xf0; channel = status & 0xf; switch (kind)` (MssStoreChannelState 0x79790). With `switch (status &
0xf0)` the channel is loaded first. In this switch the case bodies come out in the order of their labels, so the labels are
written in the order of the original's code. Two sibling cases with the same text
`data1 & 0xff` get one `and` above the branch and a second `cmp`; `(unsigned char)data1` in either case keeps them apart.

## Which variable gets esi (`-4r -s -zp4`, `__cdecl`): references in the generated code (MssRunVocBlocks 0x75D0C)

- The variable with more references in the generated code takes esi, the next one edi (measured on small functions in a loop
  with a switch: 8 references beat 5, 9 beat 4; a tie went to the parameter). A local copied from a parameter (`b = x`)
  gets no register of its own.
- A statement that compiles to no code does not count: `if (p == 0) return;`, `x = x;` and `if (0) ...` left the registers as
  they were. Renaming the variables did not change the choice either.
- The source's token count does not predict it, because one expression can give several references in the generated code.

## Relaxed aliasing (`-oa`): a struct load above a byte store (MssInstallTimbre, 0x78BF0)

- The original reads `driver->holdCount` and `driver->queuedMessageCount` before the byte stores to `g_timbreRequest`
  (`mov edi, [esi+0x14]; mov ebp, [esi+0x1a8]` ahead of `mov [0x98a2e], al`). Under `-oxt` alone Watcom keeps the byte stores
  first, because a store through a pointer may alias the struct's fields: first difference at 0x78C29.
- With `-oa` the loads move above the stores.
- The flag belongs to the unit, not the function: `m762A0` is built with `-oa` (`data/flags.csv`).

## Register allocation in the optimised unit (MssLockChannel, 0x79000)

- `register` on a local has no effect under `-4r -s -oaxt -zp4`.
- A constant that appears in a loop test and in a compare of a loaded value is one node, and it takes a register for the whole loop: `for (k = 8; k >= 1; k--)` with `channelState[k] != 1` keeps 1 in a register (edx in the original). `k > 0` removes that node, and the compare becomes an immediate.
- The allocation of the first loop depends on the code after it. Changing the loop alone does not move its registers.

## Queued bytes (MssQueueMidiMessage, 0x76450, unit m762A0)

- A queued byte is one statement: `(driver->outputBuffer + 0x100)[driver->queuedByteCount++] = status & 0xff;`. The locals that
  the decompiler shows for the count, the buffer and the byte are not in the source.
- The message size comes from a call of `MssGetMidiMessageSize`, which `-oe` expands in line.

## A register tie and the block that declares a local (MssServiceSequences, 0x773F0)

- A swap of two registers in one store (0x77948) went away only when one local of an earlier loop was removed and a
  second local was declared in the inner block that uses it. Neither change alone gives it. Try the declaration scope on
  bodies that lack other locals too, and test each result for the tied instruction, not only for its score.

## Locals of one branch are declared in its block (MssUpdateSampleGains 0x74450, `-oaxt`)

When two branches each walk a buffer, each has its own `left` in its own block, and the pointers and gains that only one
branch uses are declared there. With function-level pointers `left` and `right` kept each other's registers (EDX and EAX)
under every declaration order and loop form tried. A value used in three loops of one branch is one function-level
local: with the expression written out in some loops, only one loop had its spill in the original's slot.

## Without the optimizer: swapped slots can need the whole declaration list (MssLoadLxImage, 0x1035D)

Under `-4r -s -zp4` four 4-byte slots stayed permuted through every order of the variables concerned. The order of all
25 locals places them, with no other change: the arrays, the records and the locals without a slot take part, because
Watcom sorts all values with a sort that does not keep ties. Search over the whole list (move one to three declarations
per step, keep the orders with the fewest wrong slots); about 10,000 forms were enough.
