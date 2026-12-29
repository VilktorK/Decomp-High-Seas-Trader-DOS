# Replay: saveload

`tests/replays/saveload.txt` saves a game and loads it again in the same run. A new captain (Drake, English, the ship
Hind) is in Liverpool, and then the run does the following:

1. Goes to the cabin (port menu, Go to Cabin), opens Game Options and chooses Save Game. Slot 1 is empty, so the name
   `Start` is typed and saved. The save is at gold 5000 with nothing aboard.
2. Continues, exits the cabin, enters the market, buys one Coffee (pending, then ACCEPT), and leaves with no changes.
   The gold is 4930 and 1 Coffee is aboard.
3. Goes back to the cabin, opens Game Options and chooses Load Game. Slot 1 (`Start`) is highlighted and LOAD is
   clicked. Then CONTINUE GAME, Exit Cabin, and the market is entered again: gold 5000, 24 of 300 tons used, and no
   Coffee aboard. So the load put back the saved gold, the hold and the port's stock.

The lines up to the port menu are `tests/replays/start.txt`. The game files live in memory for this run only (the
replay writes nothing to disk), so the save and the load happen in one run.

Run it:

    tools/box python3 tools/replay.py tests/replays/saveload.txt --original --functions --twice

The output is in `build/replay/saveload/`. Each shot below is `build/replay/saveload/<name>.png`.

Last result: `saveload: 4414 pictures, 174350 ms: end of the replay` (exit 0). `--twice` passed: two runs give the same
lines.

## Shots that show the scene

The picture number is the last line of `pictures.txt` at or before the shot's millisecond.

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | 497 to 1454 | the intro, the new captain, the port and its menu (the start script) |
| `cabin` | 54400 | 1583 | the captain's cabin, after Go to Cabin |
| `options` | 58900 | 1585 | Game Options: Save Game is at x 185 to 199, y 118 to 132 |
| `save_screen` | 63400 | 1588 | Select Save Position: slots 1 to 12, all empty |
| `name_input` | 67900 | 1591 | slot 1 is highlighted and the name cursor is on it |
| `saved` | 72000 | 1597 | back in Game Options after the save |
| `cabin_saved` | 79500 | 1600 | the cabin after CONTINUE GAME |
| `port_saved` | 87000 | 2122 | the port of Liverpool after Exit Cabin |
| `market` | 94500 | 2230 | the market: Gold-5000, tonnage 24/300, nothing aboard |
| `coffee_pending` | 97650 | 2358 | one Coffee pending in the hold, Gold-4930, tonnage 25/300 |
| `coffee_bought` | 102150 | 2360 | after ACCEPT: Gold-4930, tonnage 25/300, 1 Coffee aboard |
| `left_bought` | 109650 | 2880 | the port after LEAVE with no changes |
| `menu2`, `cabin2`, `options2` | 117150 to 127750 | 2989 to 3120 | the second visit to the cabin and its Game Options |
| `load_screen` | 132250 | 3123 | Load Game: slot 1 reads `Start`, the other slots are empty |
| `load_highlight` | 136750 | 3124 | slot 1 highlighted, and the LOAD and CANCEL buttons below |
| `loaded` | 144250 | 3127 | Game Options again after LOAD |
| `cabin_loaded` | 151750 | 3130 | the cabin after CONTINUE GAME |
| `port_loaded` | 159250 | 3651 | the port after Exit Cabin |
| `market_loaded` | 166750 | 3760 | the market after the load: Gold-5000, tonnage 24/300, no Coffee aboard |
| `left_final` | 174250 | 4407 | the port after the last LEAVE (end of the replay at 174350 ms) |

## Game functions reached (`--functions`)

The run reached 128 game functions. The ones of the save and load path, and the screens the run walked through:

| Address | Name | Part |
|---|---|---|
| 0x35C67 | RunGameOptions | p35C67: Game Options (Save Game, Load Game, CONTINUE GAME) |
| 0x357EE | DrawGameOptions | p35046: the Game Options screen |
| 0x639C9 | RunSaveScreen | p636B6: the Save Game screen, slots and the name input |
| 0x630BF | DrawSaveSlots | p623C8: the slot list of the save screen |
| 0x623C8 | SaveGame | p623C8: writes game0.sav in memory (slot 1 of the screen) |
| 0x32B85 | ReadTextInput | p31CCE: the typed name `Start` |
| 0x63F62 | RunLoadScreen | p636B6: the Load Game screen, slot highlight and LOAD |
| 0x633A5 | DrawLoadSlots | p623C8: the slot list of the load screen |
| 0x62A00 | LoadGame | p623C8: reads the saved game back (the 59 blocks) |
| 0x66E86 | (unnamed, `sub_66E86`) | called by LoadGame after the load |
| 0x60DF9 | DrawShipPanel | p6010D: the ship panel, redrawn after the load |
| 0x22820 | RunCabinScreen | p22820: the cabin, entered twice before and twice after the save and load |
| 0x2306F | RunPortScreen | p2306F: the port, entered before the save and after the load |
| 0x1E1B9 | RunMarketScreen | p1E1B9: the market, before and after the load |
| 0x1BCFF | TradeGoodUnit | p1BCFF: the one Coffee bought |
| 0x1D685 | ResetTransaction | p1D685: the start of the market transaction |
| 0x32FA2 | StartNewGame | p32FA2: the new captain |
| 0x3370E | RunTitleMenu | p32FA2: the title menu, which the run passes through at the start |

`AskOverwriteSave` (0x636B6) was not reached: slot 1 was never saved a second time.

## Coordinates

These come from `RunGameOptions` (p35C67), `RunSaveScreen` and `RunLoadScreen` (p636B6), with the `code.c` of
`build/evidence/`. They are click areas, not the drawing:

- Game Options (cabin hotspot x 170 to 201, y 55 to 93, from `titles.txt`): Restart Game x 185 to 199, y 78 to 92;
  Load Game x 185 to 199, y 98 to 112; Save Game x 185 to 199, y 118 to 132; CONTINUE GAME x 98 to 160, y 168 to 182;
  END GAME x 162 to 224, y 168 to 182.
- Save and load screens: slot `n` (0 to 11) is the rows y 28 + 12n to 39 + 12n, x 39 to 281; slot 1 is `120 34`.
  The save screen's CANCEL is x 119 to 213, y 181 to 195. The load screen's LOAD is x 119 to 165, y 185 to 199, and
  CANCEL is x 167 to 213.
- Saving in an empty slot opens the name input at x 40, y 30 (`ReadTextInput`, at most 30 characters). Enter saves.
- Loading a used slot needs a first click on it (the highlight) and then LOAD. The game options stay on the screen
  after LOAD; CONTINUE GAME returns to the cabin.

## What is missing

- The title menu's Load a Saved Game path is not tried. It also calls `RunLoadScreen`, after Restart Game (YES back
  to the title, as in `titles.txt`), but this scene loads from the cabin.
- The overwrite path (`AskOverwriteSave`: SAME NAME, CHANGE NAME, CANCEL) is not tried, and neither is a save to a
  second slot.
