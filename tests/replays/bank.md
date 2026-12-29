# Replay: bank

`tests/replays/bank.txt` enters the bank of Liverpool from the port and then does the following:

1. Tries to withdraw 1 from an empty account: refused. UNIT goes 1 to 10 to 100. Tries to withdraw 100: refused.
2. Deposits 100 with one tap (Gold 4900, account 100). Holds the deposit box for 300 ms: two more units go over
   (account 300, Gold 4700), so a held deposit repeats.
3. Tries to deposit 10000 with 4700 gold: refused. Tries to withdraw 10000 from an account of 300: refused.
4. UNIT goes 1000, 10000, 100000 and wraps to 1. Withdraws 100 with one tap (account 200, Gold 4800), then 100
   twice more. The second of these takes the account from exactly 100 to 0, which is allowed.
5. Leaves with DONE, enters the bank again (account 0, UNIT 1), and leaves with DONE.

The run ends at 118000 ms with `end of the replay` (2425 pictures). `--twice` passes: two runs give the same lines.

There is no borrow and no repay in the bank. RunBankScreen only moves money between gold and the account of the
port's nation, in both directions. No symbol, no source line and no string of `original/` mentions a loan, a
borrowing or a repayment, so the scene records none.

Run it:

    tools/box python3 tools/replay.py tests/replays/bank.txt --original --functions --twice

The output is in `build/replay/bank/`. Each shot below is `build/replay/bank/<name>.png`.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro, the new captain, the port and its menu (the start script) |
| `back` | 51400 | the port again, after the checkbox of Return to Port; the hover label reads Enter Bank |
| `bank` | 56900 | Bank of England, Interest rate 9%, account 0 (left figure), Gold 5000 (right figure), UNIT 1 |
| `withdraw_refused1` | 59900 | the withdrawal of 1 from the empty account is refused: the picture changes only by the pointer |
| `unit100` | 64400 | UNIT 100 |
| `withdraw_refused100` | 67400 | 100 withdrawn from the empty account: refused, no change |
| `deposit100` | 70550 | one tap: account 100, Gold 4900 |
| `held_deposit` | 73950 | the deposit box held for 300 ms: account 300, Gold 4700 |
| `unit10000` | 78450 | UNIT 10000 |
| `deposit_refused` | 81450 | 10000 with 4700 gold: refused, account 300 |
| `withdraw_refused10000` | 84450 | 10000 from an account of 300: refused, Gold 4700 |
| `unit100000` | 87450 | UNIT 100000 |
| `unit_wrap` | 90450 | UNIT 1 again, one click after 100000 |
| `withdrawn100` | 96600 | 100 withdrawn with one tap: account 200, Gold 4800 |
| `withdrawn_all` | 101400 | the account goes 200 to 100 to 0 with two taps: account 0, Gold 5000 |
| `left` | 106900 | DONE: back in the port of Liverpool |
| `bank_again` | 112400 | the bank opened again: account 0, Gold 5000, UNIT 1 |
| `left_again` | 117900 | DONE: back in the port |

## What the run shows

- **Refusals are silent.** A refused move (deposit above the gold, withdrawal above the account) changes nothing on the
  screen, and no message or sound comes. The pictures show only the pointer moving to the box (pictures 1754, 1760,
  1773, 1774 are the refused clicks at 58400, 65900, 79950 and 82950 ms).
- **A tap moves one unit.** Move, down, up 50 ms: the panel is drawn at 69000 ms (picture 1762) and the balance is
  redrawn 50 ms later (picture 1763); the button is up before the next repeat.
- **A held deposit repeats.** With the button down from 72150 to 72450 ms, the deposit panel is drawn at 72150 and
  72301 ms (pictures 1764 and 1766), so about every 150 ms, and the release ends it after two units. The code
  (0x1F342 and 0x1F539) does not test the held flag on the deposit or the withdrawal box, only on UNIT and DONE, so
  a held withdrawal should repeat the same way. Not tested: this run only holds the deposit box.
- **UNIT cycles through six amounts:** 1, 10, 100, 1000, 10000, 100000, then 1. The comparison in the code is
  `0x186A0` (100000), so the 100000 step is part of the cycle. The symbol note of RunBankScreen lists only 1 to 10000.
- **The rate shown** is `sizeLevelUnk / 2 + 5` of the port (9% at Liverpool). DrawBankScreen computes it from the port
  record and does not read the yearly `bankRate` that UpdateBankRatesUnk changes.
- **Labels:** "Port" is drawn under the left figure (the account) and "You" over the right figure (Gold).
- **The button word** at 0x976CE, named `g_mouseLeftHeld` in the symbols, is the button state inside RunBankScreen's
  loop: the loop waits while it is 0, and the held flag clears when it goes back to 0. The held-deposit run agrees.

## Game functions reached (`--functions`)

The run reached 111 game functions. The bank's own and the ones it calls:

| Address | Name | Part |
|---|---|---|
| 0x2306F | RunPortScreen | the port; its Bank hot rectangle (100 120 in Liverpool) calls RunBankScreen |
| 0x1F2E3 | RunBankScreen | the bank loop: UNIT, deposit, withdraw, DONE |
| 0x1EFBF | DrawBankScreen | the bank screen: nation, rate, account, gold, UNIT, the buttons |
| 0x37372 | DrawPanel | the panel of the screen |
| 0x378C5 | DrawSmallPanel | the deposit, withdraw, UNIT and DONE panels |
| 0x10BED | UpdateSoundStream | called on each pass of the bank loop |
| 0x3672E | HandleKeyPress | the key presses of the intro and the port (space, the names) |
| 0x3573A | DoNothingUnk | the end of DONE |

The rest are the port's first visit (SettlePassengersAtPort 0x1F677, GenerateShipOffers 0x1FF1A, AnnounceShipReady
0x203FB, LoadPortScene 0x222F7, PlayPortMusic 0x2227B, GeneratePortCharts 0x21F25) and the day setup.
UpdateBankRatesUnk (0x38566) is not reached: it runs once a year.

## Not covered

- **Borrow and repay:** the game has no such path in the bank (see above).
- **A deposit of exactly the gold:** the code refuses only an amount larger than the gold, so an amount equal to the
  gold is allowed. The withdrawal of exactly the account is tested (`withdrawn_all`); the deposit of exactly the gold
  is not (five taps of 1000 from 5000 would do it).
- **Other ports:** only Liverpool was entered. RunPortScreen opens the bank only when the port's nation index is not 5,
  so a port of nation 5 should show no bank. Not tested.
- **The yearly update:** UpdateBankRatesUnk (0x38566) changes the accounts and the bank-fees expense once a year (see its
  symbol note); the scene does not play a year.
