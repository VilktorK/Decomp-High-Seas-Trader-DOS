# Replay: crew

`tests/replays/crew.txt` is the crew scene of Liverpool: the tavern hires sailors, soldiers and apprentices, and the
charthouse hires and replaces a helmsman.

**Status: the scene runs to its end and reaches its functions.** The tavern hires (sailors, soldiers, apprentices), the
helmsman hire with NO and YES, the dismissal message and replacement, and the empty list are all shown. One point is
open: the tavern's sailor count did not visibly drop after a hire (see below). The crew log was not opened to check the
ships' crew.

## Captain

The captain is **Koomey**, the game's name cheat (`ApplyCaptainNameCheat`, p35046). It runs after the new game is set
up and gives gold 1000000 (the charthouse shows Funds 1000000), a class 4 ship, and a helmsman of skill 10 already aboard.
That helmsman is what makes a second hire a dismissal. A new game as Drake has no helmsman, and Liverpool offers only
one candidate (`Helmsmen: 1` on the charthouse), so the replacement path is out of reach there in one port. A second
port needs a voyage, and leaving port brings a hostile ship (`sailing.md`).

The "Leave Port without a helmsman" question is not in this scene (the helmsman is aboard). It is shown in
`storm.txt`.

## Command

    tools/box python3 tools/replay.py tests/replays/crew.txt --original --functions --twice

Last results: `crew: 3145 pictures, 191750 ms: end of the replay`. The `--twice` run gave the same lines (the run before
the last edit of the comments).

The output is in `build/replay/crew/`. Each shot is `build/replay/crew/<name>.png`.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | the intro (captain Koomey, English, ship Hind), the port, the menu |
| `back` | 51400 | the port again, after Return to Port |
| `tavern` | 57900 | the tavern of Liverpool; the hover label reads Approach passenger |
| `sailor_label` | 60400 | the hover label Approach sailor |
| `sailors0` | 66900 | the sailors' hire screen: 15 eager sailors, morale Very High, Hire 0 |
| `sailors1`, `sailors2` | 70050, 73200 | a tap on + each: Hire 1, Hire 2 |
| `sailors_minus` | 76350 | a tap on -: Hire 1 sailor |
| `tavern_hired` | 81850 | after DONE: back in the tavern |
| `sailors_again` | 88350 | the sailors opened again: still 15 eager sailors, Hire 0 (the open point) |
| `sailors_again_cancelled` | 93850 | CANCEL: back in the tavern, the hover label reads Buy Estate |
| `soldiers0` | 100350 | Approach soldier: 17 eager soldiers, Hire 0 |
| `soldiers1`, `soldiers_cancelled` | 103500, 109000 | a tap on +, then CANCEL: back in the tavern |
| `apprentices0` | 115500 | Approach apprentice: 22 eager apprentices, morale Very Low, Hire 0 |
| `apprentices1`, `tavern_apprentice` | 118650, 124150 | a tap on +, then DONE: back in the tavern |
| `left_tavern` | 131650 | Leave Tavern: back in the port |
| `charthouse` | 139150 | the charthouse: Helmsmen 1, Funds 1000000 |
| `candidates` | 145650 | HIRE: the list with one candidate ("good", asking 77) |
| `confirm` | 151150 | "Hire Helmsman?" with YES and NO |
| `confirm_no` | 155650 | NO: the list closes; the helmsman aboard stays |
| `candidates2`, `confirm2` | 162150, 167650 | HIRE again, then the candidate's Hire Helmsman? box |
| `dismissal` | 173150 | "You dismiss your current helmsman before replacing him with this one." with DONE |
| `hired` | 180650 | after DONE: Helmsmen 0 (the new helmsman is hired) |
| `no_candidates` | 185150 | HIRE with no helmsman on offer: nothing happens |
| `port_again` | 191650 | DONE: back in the port |

## Open point: the tavern's sailor count

After DONE with one sailor (sailors_minus, then DONE), the hire screen is closed, but on re-entry (`sailors_again`) it
still says 15 eager sailors. A second run with two sailors hired and no minus showed the same 15. The code subtracts
the hire from the tavern count: `sub byte ptr [0x973f5], bl` at `0x3A05C` (p3985E, the DONE path), and the only other
writes to 0x973F5 are the port's visit rolls (p2306F). So the subtraction is not visibly kept, or the re-entry shows
something other than the count. Not resolved. Check it with the cabin's Crew Log (the ships' sailor count), which this
scene does not open.

## Game functions reached (`--functions`)

125 game functions were reached. The crew and helmsman ones:

| Address | Name | Part | Role here |
|---|---|---|---|
| 0x3EBE6 | RunTavernScreen | p3EB51 | the tavern loop: hover labels, the hot areas, Leave Tavern |
| 0x3DFFF | DrawTavernScene | p3D78F | the tavern picture and the people |
| 0x39CEF | RunCrewHireScreen | p3985E | the sailors', soldiers' or apprentices' hire: + and -, DONE, CANCEL |
| 0x3985E | DrawCrewHireOffer | p3985E | the offer text: the number on offer, the morale word, Hire N |
| 0x21AF0 | RunCharthouse | p217DE | the charthouse: PREV, NEXT, BUY, HIRE, DONE |
| 0x2055F | DrawCharthouseScreen | p2055F | the charts, the Helmsmen count, Funds |
| 0x217DE | HireHelmsman | p217DE | the helmsman list; a confirmed hire replaces the one aboard |
| 0x21154 | DrawHireScreen | p2055F | the list: Hire, Skill, Asking, CANCEL |
| 0x21397 | ConfirmHireHelmsman | p2055F | "Hire Helmsman?" with YES and NO |
| 0x3B7A7 | WaitForDoneButton | p3AB5A | the DONE box of the dismissal message |
| 0x21F25 | GeneratePortCharts | p217DE | the helmsman count of the port (on the first visit) |
| 0x210B2 | GenerateHelmsmen | p2055F | the candidates: skill and wage |
| 0x2306F | RunPortScreen | p2306F | the port visit: the hot rectangles, the visit rolls |
| 0x222F7 | LoadPortScene | p217DE | the port's picture after a building |
| 0x35046 | ApplyCaptainNameCheat | p35046 | the Koomey cheat: gold, the ship class, a helmsman of skill 10 |
| 0x32FA2 | StartNewGame | p32FA2 | the captain's name, the nation, the ship's name |
| 0x32E62 | PlaceTavernPeople | p31CCE | the people of the tavern at the new game |

## Notes on the controls

- A tap is `move`, `down`, `up` 50 ms (one unit). A click holds 200 ms.
- The hire screen: + at (152, 120), - at (136, 120), DONE at (124, 178), CANCEL at (176, 178).
- The charthouse: HIRE at (39, 183), DONE at (303, 183). A list candidate is the row at (17, 33). NO at (180, 105) and
  YES at (127, 104) for one candidate. The dismissal message's DONE is at (160, 38).
- Crew dismissal: the code has no direct dismissal of sailors, soldiers or apprentices. The crew leave only by
  desertion (`RollCrewDesertion`, p5EF03) or mutiny. Helmsmen are dismissed by a replacement (`HireHelmsman`).
  This scene shows the helmsman replacement only.
- The first run (captain Drake, not in the file) showed the helmsman question at Leave Port ("You do not have a
  helmsman. Are you sure you want to leave the port?", YES/NO) and gave Liverpool one candidate ("good", asking 77).
