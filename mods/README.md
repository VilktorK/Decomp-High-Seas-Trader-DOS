# Mods of the modern game

The mods change what you see and hear, never how the game plays. They are part of the modern build (`cmake --preset`, see the
`README.md` of the project) and never of the byte-accurate `HST.EXE`.

## The bar

**F1** shows and hides a bar at the top of the window. The game goes on while it is open. A click on the bar does not reach the
game. The version of the game stands at its right end.

**Window** (`display/`)

| Entry | Choices |
|---|---|
| Screen | A window, or full screen. |
| Window size | A whole multiple of the game's picture, or the largest one that fits on the monitor. You can also pull the window to any size. |
| Scaling | **True to size**: whole multiples, so all pixels of the game are equal. **Fit**: as large as the window allows, in the shape of the picture. **Fill**: the whole window, with two sides cut off. **Stretch**: the whole window, in the shape of the window. |
| Multiple | The multiple of "True to size", or the largest that fits. |
| Shape | 4:3, as a monitor of 1995 showed the picture, or square pixels (16:10). |
| Pixels | Sharp or smooth. |

**Rendering** (`text/`)

| Entry | Choices |
|---|---|
| Text at the screen's resolution | On: the texts are drawn with real fonts at the resolution of your screen. Off: the pixels of the original. |
| Lettering | Old style, close to the original's slanted letters, or plain. The small capitals of buttons and tables are always plain. |
| Text size | 80 to 130 % of the original's. |

Text that is part of a drawing stays as it is: the logos, the certificates and the credits.

**Audio** (`audio/`)

| Entry | Choices |
|---|---|
| Music | **Sound Blaster**: the music chip of the original's sound card, the default. **SoundFont**: the same music with the instruments of a SoundFont. |
| SoundFont | The `.sf2` files of the folder `soundfonts/`, which the button beside it opens. The folder is beside the settings file. |
| Music volume, Effects volume | 0 to 200 % of the original's. |

You can also drop an `.sf2` file on the window at any time. It is used where it lies, and not copied. This project has no
SoundFont: bring your own. Cannons, voices and all other effects are always those of the game.

## The first start

When the game does not know where your copy of High Seas Trader is, it asks for the folder on its window (`core/setup.cpp`), and
remembers the answer in `game-folder.txt`, beside the settings file. Delete that file to be asked again. A build without mods asks
nothing: start it with `--game FOLDER`.

## The settings file

The bar writes `settings.ini` when it closes and when the game ends:

| System | Folder |
|---|---|
| Linux | `~/.local/share/High Seas Trader/` |
| Windows | `%APPDATA%\High Seas Trader\` |
| macOS | `~/Library/Application Support/High Seas Trader/` |

`hst --settings FILE` uses another file. Each line is `name = number`, or `name = text` for the SoundFont. A line with an
unknown name, or with a number outside its range, is left out with a message. Delete the file to get all defaults back.

## Build with other mods, or none

`HST_MODS` lists the folders to build in. The default is all of them.

```sh
cmake --preset linux -DHST_MODS=display       # the Window menu only
cmake --preset plain                          # no mods, and no C++ compiler needed
```

A build folder keeps its list. `cmake --fresh --preset linux` goes back to the default.

## Add a mod

1. Make `mods/<name>/mod.cmake`, which names the sources (`MOD_SOURCES`). `mods/display` is the smallest example.
2. Define `extern const Mod g_<name>Mod` in one of its C++ files. `core/mod.h` lists what a mod can do: name settings, change the
   picture, place it, draw over it, fill a menu of the bar, and take a file that was dropped on the window.
3. Add the name to `HST_ALL_MODS` in the project's `CMakeLists.txt`.
4. Put the logic that needs no window into a C file of its own, with a test in `tests/mods/` (`tools/check_tests.py mods`).

A mod never changes a file in `src/game`, `src/library` or `src/miles`. When it must know what the game does, it hooks a
function: `MOD_HOOKS` names the function and the file that defines it, and `MOD_GAME_SOURCES` the C file with the function that
takes its place and calls the original, `HstOriginal_<function>`. `text/hook.c` does that for `DrawText`, and `audio/hook.c` for
the music. A hook holds only for calls from other files than the one that defines the function. `MOD_FONTS` builds a font file
into the program. `CMakeLists.txt` here describes all four lists.

The headless build takes the hooks too (`-DHST_HEADLESS=ON "-DHST_MODS=text;audio"`), so the replays can show that a mod leaves
the game as it is. `tools/check.sh mods` runs them.
