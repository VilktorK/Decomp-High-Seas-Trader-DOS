# Replay: nations

`tests/replays/nations.txt` starts a new game with each nation the new-game screen offers, one after another: Dutch,
French, Spanish, English and Portuguese (the order of the key checks in `StartNewGame`, p32FA2). Between two nations
the game returns to the title menu, so one run covers all five. No per-nation files were needed.

Run it:

    tools/box python3 tools/replay.py tests/replays/nations.txt --original --functions --twice

Result: `nations: 7183 pictures, 275000 ms: end of the replay`. `--twice` passed (two runs give the same lines).
Output: `build/replay/nations/` (pictures.txt, the shots as PNG, console.txt, functions.txt).

## The route per nation

1. The title: Start a New Game (222 83). The captain is Drake, the ship is Hind, for every nation.
2. The nationality screen: the five flags are chosen by the mouse position alone (no button is checked):
   Dutch (137 85), French (137 102), Spanish (137 119), English (238 85), Portuguese (238 102).
3. The first port. The home ports (the names in `original/BASE1.TXT`, ports 60, 25, 61, 23 and 27, the nation in the
   last field) are Amsterdam (Dutch), Bordeaux (French), Bilbao (Spanish), Liverpool (English) and Lisbon (Portuguese). The status line at the bottom names the
   port only while the mouse is over a building, so each port is shot with the mouse over the Market (50 140).
4. The port menu (160 100), then Go to Cabin (110 82). Leave Port is not used here.
5. The cabin: Game Options (185 70), Restart Game (192 85), "Are you sure?" YES (136 38). The cabin returns 1, so
   `RunVoyage` returns to `main`, which calls `RunTitleMenu` again. That is the way back to the menu.

## Shots that show the scene

Times are the replay's own clock (ms). The shots of each nation follow the same pattern.

| Shot | ms | What it shows |
|---|---|---|
| `dutch_name` | 26000 | the nationality screen: Dutch, French and Spanish on the left, English and Portuguese on the right |
| `dutch_port` | 36100 | the Dutch start in the port (the status line is empty: the mouse is not over a building) |
| `dutch_hover` | 43800 | "Amsterdam  Enter Market": the mouse over the Market names the port |
| `dutch_menu` | 49900 | the port menu: Leave Port, Go to Cabin, Return to Port |
| `dutch_cabin` | 56000 | the captain's cabin (the hover label View logs) |
| `dutch_options` | 60100 | the Game Options screen |
| `dutch_restart` | 63200 | "Are you sure?" over the Game Options, for Restart Game |
| `dutch_title` | 69300 | the title menu again: "What are your orders, captain?" |
| `french_hover` | 95200 | "Bordeaux  Enter Market" |
| `spanish_hover` | 146600 | "Bilbao  Enter Market" |
| `english_hover` | 198000 | "Liverpool  Enter Market" |
| `portuguese_hover` | 249400 | "Lisbon  Enter Market" |
| `french_name` / `spanish_name` / `english_name` / `portuguese_name` | 77400 / 128800 / 180200 / 231600 | the nationality screen before each choice |
| `french_title` / `spanish_title` / `english_title` / `portuguese_title` | 120700 / 172100 / 223500 / 274900 | the title menu after each restart (the last one ends the run) |

The other shots (`*_port`, `*_moved`, `*_menu`, `*_cabin`, `*_options`, `*_restart`) follow the same pattern for each
nation. The full list of times is in the table in the replay file (the `shot` lines).

## Game functions reached (`--functions`)

The run reached 114 game functions. The ones that the nations use:

| Address | Name | Part |
|---|---|---|
| 0x32FA2 | StartNewGame | the captain's name, the nationality flags, the ship name (five times) |
| 0x32B85 | ReadTextInput | the name and ship name boxes |
| 0x3370E | RunTitleMenu | the title, again after each restart |
| 0x335DB | DrawTitleMenu | the title picture |
| 0x32E62 | PlaceTavernPeople | the tavern at the start of a new game |
| 0x35046 | ApplyCaptainNameCheat | runs after each title choice |
| 0x2FB93 | RunVoyage | the sea loop, which returns to `main` when the restart leaves it |
| 0x2306F | RunPortScreen | the port of each nation |
| 0x670F6 | RunPortMenu | the port menu |
| 0x67015 | DrawPortMenu | the port menu picture |
| 0x22820 | RunCabinScreen | the cabin |
| 0x35C67 | RunGameOptions | the Game Options screen |
| 0x357EE | DrawGameOptions | its picture |
| 0x1DC06 | ConfirmAreYouSure | the Restart Game question |
| 0x4DCFE | ResetGameState | the reset of Restart Game |
| 0x3672E | HandleKeyPress | keys during the screens |

## Findings

- The run needs no `set` line and no saved game: all five nations are reached from the title by the lines alone.
- The status line over the port shows nothing until the mouse is over a building. The port of each nation is named
  in the `*_hover` shots, not in the `*_port` shots. This is the game's behaviour, not a fault of the emulator.
