# Replay: system-menus

`tests/replays/system-menus.txt` runs the game with the options `-p` and `-4`, then saves Game Options slot 1 and
saves into the used slot three ways: CANCEL, CHANGE NAME and SAME NAME in the Overwrite? box. It ends by pausing the
port with `p` and resuming with `space`. The lines up to the port menu are `tests/replays/start.txt`.

Run it:

    tools/box python3 tools/replay.py tests/replays/system-menus.txt --original --functions --twice

The output is in `build/replay/system-menus/`. Each shot below is `build/replay/system-menus/<name>.png`.

Last result: `system-menus: 2451 pictures, 144700 ms: end of the replay`, with no failure message from the tool. `--twice`
passed: the two runs gave the same lines.

## What the run does

1. The options `option -p` and `option -4` are on the command line (argv 1 and 2). At the start, `RunGame` (0x31F23)
   calls `LoadPDelayTable` (0x31CF0) for `-p` and `Load4DelayTable` (0x31D44) for `-4`. Both read 25 delay values from
   `PDELAY.TXT` and `4DELAY.TXT` in the game folder (`original/`, 120 bytes each). No `file` line is needed: the
   emulator reads a file from the game folder when the replay has no `file` line for it.
2. The start route: intro, a new English captain Drake, the ship Hind, the first port, the port menu, Go to Cabin.
3. Game Options, Save Game, slot 1 (empty): the name `Start` is typed and saved.
4. Save Game again, slot 1 (used): the Overwrite? box. CANCEL returns 0 (the slot list again). The save screen's
   CANCEL returns to Game Options.
5. Save Game, slot 1, the box, CHANGE NAME returns 2: slot 1 is cleared, the name `Other` is typed and saved.
6. Save Game, slot 1, the box (slot 1 reads `Other`), SAME NAME returns 1: slot 1 is saved again under its name.
7. CONTINUE GAME (the cabin), Exit Cabin (the port).
8. `key p` in the port calls `HandleKeyPress` (0x3672E), which calls `WaitForKey` (0x3671F): the port waits. The
   `paused` shot is 2 s after the `p`; `key space` comes 2 s after that and ends the pause, and the port goes on.

## Shots that show the scene

The picture number is the last line of `pictures.txt` at or before the shot's millisecond.

| Shot | ms | Picture | What it shows |
|---|---|---|---|
| `name`, `port`, `moved`, `menu` | 26000 to 48300 | 485 to 1442 | the intro, the new captain, the port and its menu (the start route) |
| `cabin` | 54400 | 1571 | the captain's cabin, after Go to Cabin |
| `options` | 58900 | 1573 | Game Options (Save Game at x 185 to 199, y 118 to 132) |
| `save_screen` | 63400 | 1576 | Select Save Position: slots 1 to 12, all empty |
| `name_input` | 67900 | 1579 | slot 1 empty, the name cursor on it |
| `saved` | 72000 | 1585 | Game Options after the save: slot 1 reads `Start` |
| `save_again` | 76500 | 1588 | the save screen with slot 1 used (`Start`) |
| `overwrite_box` | 81000 | 1590 | the Overwrite? box over slot 1: SAME NAME, CHANGE NAME, CANCEL |
| `overwrite_cancelled` | 85500 | 1593 | after CANCEL: the slot list, slot 1 still `Start` |
| `options_cancelled` | 90000 | 1596 | after the save screen's CANCEL: Game Options |
| `save_again2`, `overwrite_box2` | 94500, 99000 | 1599, 1601 | the box again, before CHANGE NAME |
| `change_name_input` | 103500 | 1605 | CHANGE NAME: slot 1 is cleared and the name cursor is on it |
| `changed` | 107600 | 1611 | Game Options after the save under the name `Other` |
| `save_again3`, `overwrite_box3` | 112100, 116600 | 1614, 1616 | the box over slot 1, which reads `Other` |
| `same_name_saved` | 121100 | 1619 | Game Options after SAME NAME (the save kept the name `Other`) |
| `cabin_back` | 128600 | 1622 | the cabin after CONTINUE GAME |
| `port_back` | 136100 | 2144 | the port after Exit Cabin |
| `paused` | 139600 | 2244 | the port during the pause after `key p`: nothing new is drawn, as `WaitForKey` only waits |
| `resumed` | 144600 | 2444 | the port after `key space` |

## Game functions reached (`--functions`)

The run reached 124 game functions. The four target functions:

| Address | Name | Part | What the run shows |
|---|---|---|---|
| 0x636B6 | AskOverwriteSave | p636B6 | the Overwrite? box; returns 0 (CANCEL), 2 (CHANGE NAME) and 1 (SAME NAME), each once |
| 0x31CF0 | LoadPDelayTable | p31CCE | called by RunGame for `option -p` at the start |
| 0x31D44 | Load4DelayTable | p31CCE | called by RunGame for `option -4` at the start |
| 0x3671F | WaitForKey | p35C67 | called by HandleKeyPress for `key p` in the port; `key space` ends it |

Other functions of the scene, by name: RunGame 0x31F23, ClearTextScreen 0x31CCE, LoadSoundConfig 0x31E10,
ReadTextInput 0x32B85 (the new name), PlayIntro 0x32D42, StartNewGame 0x32FA2, RunTitleMenu 0x3370E,
DrawTitleMenu 0x335DB, ApplyCaptainNameCheat 0x35046, DrawGameOptions 0x357EE, RunGameOptions 0x35C67,
HandleKeyPress 0x3672E, RunCabinScreen 0x22820, RunPortScreen 0x2306F, RunPortMenu 0x670F6, RunSaveScreen 0x639C9,
DrawSaveSlots 0x630BF, SaveGame 0x623C8, LoadLbm 0x6B1F1 (the save screen's background).

RunLoadScreen (0x63F62) and LoadGame (0x62A00) are not in the list: this scene never loads.

All 124 reached functions, by part:

- p10B8B: UpdateSoundStream 0x10BED, CloseSoundStream 0x10C47, PlayMusic 0x10E3F, PlaySoundEffect 0x11257,
  CalcCannonTons 0x115F8, CalcSupplyTons 0x11659, CalcPassengerTons 0x11775, CalcCargoTons 0x117CD,
  CalcTotalTons 0x118B7, RaiseEstatePricesUnk 0x11A2A, ResetPortGoods 0x11AD1
- p1F2E3: SettlePassengersAtPort 0x1F677, GenerateShipOffers 0x1FF1A, AnnounceShipReady 0x203FB
- p2055F: GenerateHelmsmen 0x210B2
- p217DE: GeneratePortCharts 0x21F25, PlayPortMusic 0x2227B, LoadPortScene 0x222F7
- p22820: RunCabinScreen 0x22820
- p2306F: RunPortScreen 0x2306F
- p2FB93: RunVoyage 0x2FB93
- p31CCE: ClearTextScreen 0x31CCE, LoadPDelayTable 0x31CF0, Load4DelayTable 0x31D44, LoadSoundConfig 0x31E10,
  RunGame 0x31F23, RandomBelow 0x32624, LoadSeaMap 0x32644, FreeSeaMap 0x32778, LoadGameGraphics 0x3279C,
  ReadTextInput 0x32B85, PlayIntro 0x32D42, PlaceTavernPeople 0x32E62
- p32FA2: StartNewGame 0x32FA2, DrawTitleMenu 0x335DB, RunTitleMenu 0x3370E, LoadPortTable 0x3399E
- p33DAB: LoadPortCoordsAndRegionTables 0x33DAB, InitPairTableUnk 0x3454B, InitRouteTableUnk 0x3461F,
  InitShipClassTable 0x3471F, UpdateRateTotalsUnk 0x3491C, ResetVoyageState 0x34A25
- p35046: ApplyCaptainNameCheat 0x35046, SetupStartingChart 0x35478, InitShipClasses 0x35535, DrawGameOptions 0x357EE
- p35C67: RunGameOptions 0x35C67, WaitForKey 0x3671F, HandleKeyPress 0x3672E
- p36850: InitDistanceTables 0x36850, LoadTrigTable 0x36988, LoadWindChartsAndZones 0x369CD, PlacePortsOnSeaMap 0x36CB1,
  DrawPanel 0x37372, DrawTileStripUnk 0x377E9, DrawSmallPanel 0x378C5
- p37BB3: DrawSeaDate 0x3846F
- p57DE7: TryGrantNextTitle 0x5822F
- p5EF03: RunTaxCollector 0x5FE44
- p6010D: GeneratePassengers 0x605B5, LoadShipClassImageUnk 0x60DA6, DrawShipPanel 0x60DF9
- p60F90: PlayAnimation 0x616FD, OpenAnimStream 0x61C70, AdvanceAnimFrame 0x61DC5, CloseAnimStream 0x61E87,
  ApplySequencePalette 0x61ECC, DecodeXorFrame 0x61FB6, InitAnimState 0x621D1, FreeAnimState 0x6221E, AllocAnimState 0x62279
- p623C8: SaveGame 0x623C8, DrawSaveSlots 0x630BF
- p636B6: AskOverwriteSave 0x636B6, RunSaveScreen 0x639C9
- p65EC8: CreateSpriteSheetList 0x66C74
- p66DDC: UpdateArtPrice 0x66E86, InitShotState 0x66EC6, DrawPortMenu 0x67015, RunPortMenu 0x670F6
- p672CE: UpdateTurn 0x672CE, PlaceChartMarkers 0x6797B, HandleTimerInterrupt 0x68365, HandleMouseEvent 0x6849C
- p68664: InstallInterruptHandlers 0x688A5, InitMouse 0x689CE, LockMemoryRegion 0x68B73, FadeInPalette 0x68C55,
  FadeOutPalette 0x68CC3, SetVgaPalette 0x68DB2, AllocSurface 0x68E15, CopySurface 0x68ECA, ShowSurface 0x68EEF,
  CopySurfaceToScreen 0x68F2C, LoadPaletteFile 0x68F4C, CopySurfaceRectToScreen 0x68FC6,
  CopySurfaceRectTransparent 0x692ED, CopySurfaceRect 0x693D2, CopyPackedRectToScreen 0x69580,
  CopyPackedRectToSurface 0x69609, GetRectSideFlagsUnk 0x69977
- p699F9: ClipLineToRect 0x699F9, PlotPixel 0x69EA0, DrawSurfaceLine 0x6A04B, DrawSurfaceRectOutline 0x6A251,
  MeasureGlyphAdvance 0x6A393, CreateFont 0x6A403, MeasureTrimmedGlyphAdvance 0x6A4DC, CreateTrimmedFont 0x6A551,
  DrawText 0x6A6BE, BlitGlyph 0x6A89D, DrawTextInColor 0x6AAC1, DrawGlyphInColor 0x6AC5B, CreateSpriteList 0x6ACB3
- p6AD8F: PutSprite 0x6AD8F, LoadLbm 0x6B1F1, LoadPartialLbm 0x6B48F, SetupMouseShape 0x6B965, ShowMouseCursor 0x6B9E0,
  HideMouseCursor 0x6B9FE, DrawMouseCursor 0x6BB6D, CopyRectToBuffer 0x6BD37, SetVideoMode13h 0x6BD99

## Coordinates

These are click areas from `RunSaveScreen` and `AskOverwriteSave` (p636B6), with the `code.c` of `build/evidence/`:

- Overwrite? box (over a used slot): SAME NAME x 128 to 190, y 82 to 95 (click `160 88`, returns 1); CHANGE NAME
  x 128 to 190, y 98 to 112 (`160 105`, returns 2); CANCEL x 128 to 190, y 114 to 128 (`160 121`, returns 0).
- Save screen CANCEL: x 119 to 213, y 181 to 195 (`160 188`).
- A saved name is typed at x 40, y 30 for slot 1 (`ReadTextInput`). CHANGE NAME clears the slot first.

## What is missing

- The load side (RunLoadScreen, LoadGame) is in `saveload.md`, not here.
- WaitForKey is reached only in the port. The cabin and the voyage also call HandleKeyPress and were not tried.
- The delay options are on for the whole run, so the scene does not show the game without them. Neither
  `option -p` alone nor `option -4` alone was run.
