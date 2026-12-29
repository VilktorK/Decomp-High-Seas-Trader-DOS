# Time in the game

## The virtual clock

The emulator (`tools/oracle`) and the headless standalone game keep a clock that depends only on what the game
calls, never on the speed of the host. It advances here:

| Call | Time |
|---|---|
| `delay(n)` | n ms |
| keyboard poll (`kbhit` when no key is pending, `getch`), mouse state (int 33h function 3) | 1 ms |
| clock or date read | 1 ms |
| read of the VGA status port `0x3DA` | 0.1 ms; retrace is the last 1.2 ms of every 14.286 ms (70 Hz) |

Replay events happen when the clock passes them. A picture is recorded at each advance when the screen or the
palette differs from the last one.

## Paced loops

These loops ran as fast as the computer allowed, and something in them moves with each pass. `tools/oracle/waits.csv` gives
each loop head the time of one pass, at sea and in combat (`g_inCombat`), and the number of keyboard polls in the pass. The
source has the same time at the top of the loop body: `HW_PACE(microseconds, polls)`, which is nothing under Watcom. The
`delay` calls of a pass come on top.

| Loop | Function | Measured pass | Time in `waits.csv` | What moves |
|---|---|---|---|---|
| `0x22EC1` | `RunCabinScreen` | 1.6 ms, 2.3 ms with a hover label | 1600 | hover labels |
| `0x23A6E` | `RunPortScreen` | 4.76 ms on average, 1.4 ms without the animation, 56 ms with a new picture | 4800 | the port picture, every 15 passes |
| `0x2FD18` | `RunVoyage` | 17.6 ms at sea, 24.8 ms in combat | 17600, 24800 | ships, wind, shots |
| `0x3ECF6` | `RunTavernScreen` | 2.33 to 2.49 ms on average, 1.9 ms without drawing the scene again | 2400 | the tavern picture, every 20 passes |
| `0x52E17` | `RunBoarding` | 0.04 ms, and 0.02 ms for its `kbhit` | 60 | a round of the fight, every 3000 passes |
| `0x619AC` | `PlayAnimation` | 33.4 ms | 33400 | one picture of an animation file |
| `0x68C7E` | `FadeInPalette` | 1.55 ms | 1550 | one of 63 steps of the fade |
| `0x68D56` | `FadeOutPalette` | 1.76 ms | 1750 | one of 64 steps of the fade |

- **The reference computer** is a 486DX2-66, which DOSBox plays as 26800 instructions per millisecond. A faster or slower
  computer of the time gave other speeds; the original has no speed of its own here.
- **Loops of the game** were measured by counting instructions in the emulator, over 300 passes, which hold whole periods of
  the animated screens:

      tools/box python3 tools/replay.py tests/replays/<scene>.txt --original --pace 23A6E

- **The fades and `kbhit`** were measured with a small program with the code of `src/library/parts/p68664.c`, compiled with
  Watcom 9.5b and run in DOSBox at that speed, because their time is mostly port writes and DOS calls. `SetVgaPalette` alone
  takes 1.26 ms.
- **The headless clock** moves 1 ms at each keyboard poll, so the emulator and the headless build add only the rest of the
  time: nothing in `RunBoarding`, whose poll already takes longer than its pass. The SDL build waits for the time in the table.
- **Late passes.** The SDL build cannot sleep less than a millisecond. A pass that ends up to 20 ms late is made up by the next
  ones, so the average is right. A pass that is later than that is not made up.

## Loops that need no pace

**Waits for a click or key.** Nothing moves but the mouse cursor, so the speed does not show. The source has `HW_IDLE()` in
them:
`0x22715` `ShowWorldMap`, `0x2C5C0` `ShowTitles`, `0x2CD8E` `ShowGuildRatings`, `0x2CF73` `RunCabinLogMenu`,
`0x32BEA` `ReadTextInput`, `0x331C2` `StartNewGame`, `0x3B7F9` `WaitForDoneButton`, `0x3B94F`
`WaitForCombatDoneButton`, `0x40908` `WaitForOutfitClick`, `0x42B82` `ConfirmCost`, `0x4899E` `ViewShipOffer`,
`0x551C7` `ShowBankruptcyEnding`, `0x553B6` `ShowCaptainSinkEnding`, `0x55D00` `ReplaceLostShip`, `0x57F9B`
`ShowEndingAndQuit`, `0x58742` `ChooseStrandedPassengers`.

**A timed wait.** `0x61B96` in `PlayAnimation` waits for a key or for the clock (`time`), so its length is set by
the clock, not by the machine.

**Loops with `delay`.** Most screens call `delay` in their loops, for 50 ms or more in most of them. The work of a pass is small
against that.

The list comes from a scan of the backward jumps of every game function and of the calls in their bodies, and from a run of
all replays with `--unpaced`, which names the places where much work goes by before a poll. No loop of the game or its
graphics library waits on the mouse callback's variables (`0x976BE`–`0x97704`) without a call that moves the clock. The
emulator stops and names a loop that does not move the clock; then give it a row in `waits.csv`, and put `HW_PACE` into the
same loop of the source.

## The timer handler

`InstallInterruptHandlers` puts `HandleTimerInterrupt` (`0x68365`) on INT 1Ch. It runs 18.2 times a second (PIT
1193182 Hz / 65536), steps the due palette cycles and fades, and waits for the retrace inside the handler. The
emulator and both backends run it on their clocks. While it runs, no further tick and no input arrive.

## The Miles timer in the portable build

`src/platform/port/miles_timer.c` holds the timer and interrupt routines of `src/miles/dos/p730F4.asm` in C: the handle
table, the states, the periods, the lock counts, the order of the start, stop and release calls, and the tick. The DOS
build runs the tick from the PIT through INT 08h. The portable build has no PIT, so `HstMilesTimerRun(microseconds)`
(`miles_port.h`) plays that part: the fill callback calls it with the time its buffer covers.

- **Ticks.** The PIT counts 1193182 times a second. Every divisor counts (the game's `MssSetPitDivisor`, where 0 means
  65536 counts, 18.2 ticks a second) the tick runs once. Each tick adds the interval (the shortest period of the timers in
  use) to the elapsed time of every started timer. A timer that reaches its period queues one call, however many periods
  passed. The queued calls run at once unless the timer lock is held, and then at a later tick. Time that is not yet a
  whole tick is kept for the next call.
- **Chain timer.** Slot 15 has the period 54925 us and chains to the BIOS tick, which calls INT 1Ch. The headless build runs
  the game's handler there (`VgaTimerTick`), so its ticks come at the original's times. The SDL backend runs the handler
  itself at 18.2 Hz, because the chain ticks on the audio thread.
- **Interrupt flag and audio lock.** `MssSaveEflagsAndDisable` and the timer lock count (`MssIncTimerLockCount`) hold the
  audio lock (`PlatformLockAudio`) with one nesting count: the first hold locks it and the last release unlocks it. So
  a callback never runs while the game is inside a timer call or a disabled section. The original defers the callbacks for
  that case with the lock count; the port's tick waits for the section to end. Inside `HstMilesTimerRun` the platform
  already holds the lock, so the holds that the callbacks take change nothing.
- **Not modelled.** The real-mode vectors (kept in a table; nothing runs from them), IRQ handlers (an IRQ is recorded,
  none comes), locked memory (the platform answers the lock), a store to handle -1 in `MssSetTimerPeriod` (the original
  writes outside the table), and a rate of 0 in `MssSetTimerFrequency` (a divide error in the original).

## Sound time

The sound hardware has two kinds of events: a tick of the PIT, whose divisor the library programs, and the end of a block
that the card plays. `HstSoundNext` tells when the next one comes and `HstSoundRun` runs it (`miles_port.h`). When both
come at the same microsecond, the tick is first.

- **SDL build.** The audio device sets the time: each of its 44100 frames a second is 22 or 23 microseconds. The events of a
  frame run before its sample is taken.
- **Headless build and emulator.** The virtual clock sets the time, so both games play each sound at the same microsecond.
  While a driver has interrupts off, only the clock moves. The events that came due run afterwards.

The card's own times (bytes, blocks, stop) are in `src/platform/port/miles_driver.md`.
