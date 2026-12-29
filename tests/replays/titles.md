# Replay: titles

`tests/replays/titles.txt` goes to the cabin of a new captain and opens the two rating screens, View Titles and Guild
Ratings. Then it leaves the captain's game and starts a second one, a captain named Gman, and opens them again.

1. Drake (English, the ship Hind) in Liverpool, then the port menu and Go to Cabin: this is `start.txt` plus the cabin.
2. View Titles: the medals screen (ShowTitles), with no medals at rank 0.
3. Guild Ratings (ShowGuildRatings): the Peddler, Nobility at 1 and the other three ratings at 0.
4. Game Options (cabin x 170 to 201, y 55 to 93), Restart Game, and YES on "Are you sure?": ResetGameState and the
   title menu again.
5. A new captain, Gman: the game's name cheat (ApplyCaptainNameCheat) makes the rank 2, a Tradesman, with gold 50000.
   Then the cabin, View Titles (two medals) and Guild Ratings (the Tradesman and what rank 3 needs).

The run ends with `end of the replay`. `--twice` passes: two runs give the same lines.
The file has no `set` line and no saved game: the rank comes from the cheat, which is the game's own path.

Run it:

    tools/box python3 tools/replay.py tests/replays/titles.txt --original --functions --twice

The output is in `build/replay/titles/`. Both screens stay until a mouse button is pressed anywhere, so each has a second
click that closes it.

## Shots that show the scene

| Shot | ms | What it shows |
|---|---|---|
| `cabin` | 54400 | the cabin, Drake |
| `titles` | 58900 | View Titles, Drake (rank 0): the plaque with "Click to Exit" and no medals |
| `ratings` | 67900 | Guild Ratings, Drake: Peddler; Daring, Honor and Loyalty at 0, Nobility at 1; needed 15, 25 average, MIN. ESTATE NONE, MIN. TREASURE 0 |
| `titles_closed`, `ratings_closed` | 63400, 72400 | the cabin again, after each screen |
| `options` | 76900 | the cabin's Game Options panel |
| `restart_prompt` | 81400 | "Are you sure?" over the options panel, with YES and NO |
| `title_again` | 88900 | the title menu after the restart: "What are your orders, captain?" |
| `name_gman` | 98400 | the captain's name, Gman, and the nationality choice |
| `port_gman` | 108500 | the port of Liverpool for Gman |
| `cabin_gman` | 126800 | the cabin, Gman |
| `titles_gman` | 131300 | View Titles, Gman (rank 2): two medals on the plaque |
| `ratings_gman` | 140300 | Guild Ratings, Gman: Tradesman; the same ratings; needed 35 and 45 average, MIN. ESTATE MEDIUM, MIN. TREASURE 3 |
| `titles_gman_closed`, `ratings_gman_closed` | 135800, 144800 | the cabin again, after the second pair of screens |

## Game functions reached (`--functions`)

The run reached 117 functions. The ones that this scene uses:

| Address | Name | Part |
|---|---|---|
| 0x22820 | RunCabinScreen | the cabin and its hotspots |
| 0x2C479 | ShowTitles | View Titles: the medals for g_player.rank, "Click to Exit" |
| 0x2C63B | ShowGuildRatings | Guild Ratings: the four ratings, the rank's needs, AVERAGE NOW |
| 0x57D53 | CopyRankTitle | the title of the rank (Peddler, Tradesman) |
| 0x35C67 | RunGameOptions | the Game Options panel |
| 0x357EE | DrawGameOptions | the panel of the options |
| 0x1DC06 | ConfirmAreYouSure | the "Are you sure?" panel |
| 0x4DCFE | ResetGameState | Restart Game |
| 0x3370E | RunTitleMenu | the title menu after the restart |
| 0x335DB | DrawTitleMenu | the title menu's picture and entries |
| 0x32FA2 | StartNewGame | the new game (both captains) |
| 0x32B85 | ReadTextInput | the captain's name and the ship's name |
| 0x35046 | ApplyCaptainNameCheat | the name Gman: rank 2, gold 50000 |
| 0x2FB93 | RunVoyage | the voyage loop that the restart leaves |
| 0x5822F | TryGrantNextTitle | reached during the run; grants nothing here |

`ShowNewTitle` (0x580DF) was not reached: no title was granted in this run.
