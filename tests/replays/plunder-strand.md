# Replay: plunder-strand (the STRAND box of the plunder, ChooseStrandedPassengers 0x58703)

**Status: complete.** `tests/replays/plunder-strand.txt` reaches the STRAND box of the plunder's cargo page
(`RunPlunderScreen`, 0x58C37) and runs `ChooseStrandedPassengers` (0x58703) four times, which draws
`DrawStrandChoices` (0x584E6) each time. It marks passengers, removes them at DONE, and ends with ACCEPT and the
end of the autocombat. The run passes `--twice`.

It starts as `tests/replays/boarding-won.txt` (the same lines up to the cargo page at 155.2 s). The passengers are not
taken aboard in play: the passenger records are written with timed `set` lines (see below).

## Command and result

    tools/box python3 tools/replay.py tests/replays/plunder-strand.txt --original --twice --functions

Result: `plunder-strand: 2237 pictures, 209300 ms: end of the replay`, and `--twice` gave the same lines (no "two runs
give different lines"). Output: `build/replay/plunder-strand/` (`pictures.txt`, the shots as PNG, `console.txt`,
`functions.txt`, 181 functions). The console has only the banner, no error.

## What the run does (the timeline of the replay lines)

1. The lines of `boarding-won.txt`: the intro, the first port, Leave Port (no helmsman), the sea combat, and the
   AUTO click at 150.2 s with the same `set` lines. The boarding is won at once; "After scouring the ship..."
   (DONE at (160, 38)) at 152.2 s; DONE at 153.2 s gives the cargo page (shot `cargo`, 155.2 s).
2. Round 1 (155.2 s): the `set` lines (all at 155.2 s, with the click): `g_player.passengerCount` 2 and the two passenger records.
   STRAND click (176, 187) starts `ChooseStrandedPassengers`. Row 0 is marked, then DONE (160, 177). The kind 0
   passenger leaves (honour -6). The kind 1 passenger moves to row 0.
3. Round 2 (166.2 s): STRAND again (count 1). Row 0 is marked, DONE. The kind 1 passenger leaves (honour -2).
4. Round 3 (177.2 s): the `set` lines again (count 2 and two records: kind 3 and kind 4). Both rows are marked (rows 0 and 1),
   then DONE. Only the kind 3 passenger leaves (encounter/loyalty -6). The kind 4 passenger moves into row 0 and
   stays aboard (see the finding below).
5. Round 4 (189.2 s): STRAND again (count 1, the kind 4 passenger). Row 0 is marked, DONE. The kind 4 passenger
   leaves (-12 on the same float).
6. ACCEPT (223, 184) at 200.2 s, DONE of "Autocombat completed." (214, 75) at 206.2 s, and the end at 209.3 s.

## The set lines and why

The passenger table is `g_passengers` at 0x9AEDC, 4 slots of 20 bytes (`data/symbols/fields.csv`). The lines set
each slot's fields that `DrawStrandChoices` reads and that the removal tests:

| Field | Offset in a record | Used for |
|---|---|---|
| destinationPort (int) | +0 | the port name, read from the 519-byte port record at 0xB0814 + 519 x port |
| goldReward (int) | +4 | the Pay line |
| tag2Unk (char) | +9 | the good of the Cargo line (`CopyGoodName`; -1 shows "None") |
| refUnk (int) | +10 | the tons of the Cargo line |
| kind (char) | +18 | the penalty when the passenger leaves (0 and 1 to honour, 3 and 4 to the float at 0xB8D21) |

Record 0 is 0x9AEDC, record 1 is 0x9AEF0. The lines write, for example, `set 0x9AEEE char 0` (record 0's kind) and
`set 0x9AF02 char 1` (record 1's kind). `g_player.passengerCount` (0xB8B37, a char) is set to 2 before the first click. The STRAND box calls
`ChooseStrandedPassengers` only when the count is above 0 (the globals note: a signed byte).

The records written: round 1 is Boston (port 1, pay 150, Tobacco 20 tons, kind 0) and New York (port 2, pay 80, Opium
10 tons, kind 1). Round 3 is Boston (pay 200, Tobacco 20 tons, kind 3) and New York (pay 90, Grain 15 tons, kind 4).
The port names come from the port records (port 1 is Boston, port 2 is New York, as shown on the screen).

Not checked: whether the drawing works with no passenger record written (only `g_player.passengerCount` set). The replay
writes the records, so it does not show that case.

## Shots that show the scene

The picture number is the last line of `pictures.txt` at or before the shot's time (the picture the shot shows).
`build/replay/plunder-strand/<name>.png` is the shot.

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `cargo` | 155200 | 2061 | the cargo page: STRAND, ACCEPT, CANCEL, "Tonnage used: 23/300" |
| `strand_1` | 158200 | 2062 | "Strand which passengers?": Boston (Tobacco, 20 tons, pay 150) and New York (Opium, 10 tons, pay 80), both boxes plain, DONE at the bottom |
| `strand_1_marked` | 161200 | 2064 | row 0's box in the marked style (style 4, the darker box) |
| `strand_1_done` | 165200 | 2067 | the cargo page after DONE, one passenger aboard |
| `strand_2` | 169200 | 2069 | one row: New York (Opium, 10 tons, pay 80) |
| `strand_2_marked` | 172200 | 2071 | the one row marked |
| `strand_2_done` | 176200 | 2074 | the cargo page after DONE, no passenger |
| `strand_3` | 180200 | 2076 | two rows: Boston (Tobacco, 20 tons, pay 200) and New York (Grain, 15 tons, pay 90), both plain |
| `strand_3_marked` | 184200 | 2080 | both rows in the marked style (row 0 and row 1) |
| `strand_3_done` | 188200 | 2083 | the cargo page after DONE, New York still aboard |
| `strand_4` | 192200 | 2085 | one row: New York (Grain, 15 tons, pay 90) |
| `strand_4_marked` | 195200 | 2087 | the one row marked |
| `strand_4_done` | 199200 | 2090 | the cargo page, no passenger; "Tonnage used: 23/300" |
| `auto_1` | 152200 | 2057 | "After scouring the ship..." (the plunder message, DONE) |
| `after_plunder` | 203200 | 2218 | "Autocombat completed." with DONE at (214, 75) |
| `sea_after` | 209200 | 2236 | the sea view after the autocombat, the enemy gone from the minimap |

The third checksum of `pictures.txt` (the saved globals) changes at each DONE: pictures 2067, 2074, 2083, 2090. The
set lines of rounds 1 and 3 change it too (pictures 2061 and 2075). The honour and loyalty values are not on the screen,
so this is the way to see that a removal happened.

## Game functions reached (`build/replay/plunder-strand/functions.txt`, 181 functions)

Three are new against `boarding-won` (178 functions):

| Address | Name | Part |
|---|---|---|
| 0x58703 | ChooseStrandedPassengers | p57DE7: the STRAND loop, the marker and DONE boxes, the removal |
| 0x584E6 | DrawStrandChoices | p57DE7: the "Strand which passengers?" panel with its rows |
| 0x5843F | CopyGoodName | p57DE7: the good of the Cargo line |

Also reached (from `boarding-won`): `RunPlunderScreen` 0x58C37, `AwardPlunderGold` 0x58AE6, `PlayDigiClip` 0x66DDC
(the "pv17.raw" clip that `ChooseStrandedPassengers` plays on each start; no error came back), `DrawCargoTable`, and the
combat functions. The full list is in `functions.txt`.

## Findings

- **Two marked passengers: only the first leaves** (round 3). `ChooseStrandedPassengers` (p57DE7.c, the removal loop)
  does `i++` after a removal, and `marked[i] = marked[i + 1]` moves the second mark into slot 0. The loop then ends
  (`i < g_player.passengerCount` fails, because the count is now 1). So the second marked passenger is not checked: it stays
  aboard, with no honour or loyalty change, though its box was marked. The screen of round 4 shows it still there
  (`strand_4`). This is what the original does.
- **Honour or loyalty (naming).** The kind 0 and kind 1 penalties go to `g_player.honor` (0xB8D1D). The kind 3 and kind 4
  penalties go to the float at 0xB8D21. The symbols call that `g_player.scoreUnk`, but `ShowGuildRatings` (0x2C63B)
  prints it as "Loyalty". So for kinds 3 and 4 the loss is loyalty, not honour.
- **The 519-byte records** at 0xB0814 are the port records (the destination name), not the passenger records. The
  passenger records are 20 bytes at 0x9AEDC. The replay writes the latter with `set` lines.
- **No passenger in play.** The passengers are set by `set` lines. Taking a passenger aboard in
  the tavern (as `passengers.txt` does) would fill the records with the game's own code; this run did not do that.

## Not done / next steps

1. Whether the drawing works with no passenger record written was not checked.
2. The kinds 0, 1, 3 and 4 penalties are shown only in the code and by the changes of the saved globals (the
   pictures); the honour and loyalty values are not read out. A Guild Ratings shot would show the honour value.
