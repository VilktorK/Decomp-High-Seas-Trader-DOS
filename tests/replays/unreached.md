# Unreached functions: why the 29 replays miss them

The 137 functions that the first 29 replays did not reach, each once. The facts come from
the code (`build/units/*/code.c`, `build/evidence/*/code.asm`), the notes in `data/symbols/`, and the emulator source
`tools/oracle/machine.py` and `tools/replay.py`.

Method. "Reached" means listed in `build/replay/<scene>/functions.txt` for one of the 29 replays (349 functions).
Callers come from every `call` and `jmp` of the 103 parts' `code.asm`, from a scan of the code bytes of
`original/HST.EXE` for E8/E9 targets, from the `mov`/`push` immediates of the same listing, and from the absolute
32-bit words of the EXE (one hit, not a pointer to these functions). "No call" means none of these finds one.

Caveats. `rocks` has no `functions.txt` (its run had no `--functions`), so its coverage is not counted.
The emulator's limits that matter here: `SOUND.CFG` is
`0F 01 04 01 43` (driver 15, no case in RunGame); INT 10h only sets the mode and the palette, so VESA stops the run;
INT 33h serves functions 0 to 4, 7, 8, 0C, 0FH and 1AH only; INT 9 is never delivered (keys come through INT 21h); a `key` line sends
one byte, and only up, down, left, right, home, pgup, pgdn and f1 to f10 send a 0 byte first. Alt+X (0, then '-') cannot
be sent.

Counts: (a) 9, (b) 74, (c) 54 (12 scenes, 2 without a scene) before the new scenes below.

Update (scenes `spawn-upgrade` and `port-popup`, `--twice --functions`). Now reached: `0x42F23` UpgradeAllAtPort, `0x4EA10`
SpawnShipGroup and `0x4E4E4` InitShipNearPlayer (spawn-upgrade); `0x29E7A` PlacePortPopup (port-popup, not one of the 137 rows).
So (c) is 51 and the 137 rows have 134 unreached. Still not reached: `0x622E3` FadePalette (c12), see spawn-upgrade.md.

## (a) Sound is off (9)

- `0x10B8B` LoadSoundStreamBuffer (p10B8B): only caller UpdateSoundStream; no stream is ever opened (StartSoundStream never runs, see below).
- `0x10BDA` IsSoundStreamOpen (p10B8B): PlaySoundEffect, after its guard `g_digitalOff != 0 || g_soundReady == 0` returns at once.
- `0x10C99` StartSoundStream (p10B8B): PlayDigiClip, which needs g_digitalAllowedUnk and g_digitalOff = 0; g_digitalOff is 1 at start and cleared only for a digital driver.
- `0x10DE4` InitMusicDriver (p10B8B): RunGame's switch on g_soundDriver (0xB8ED3) has no case for 15 (`cmp al, 0xE; ja`).
- `0x10F19` LoadSoundSlot (p10B8B): PlaySoundEffect, after the same guard.
- `0x10F58` LoadCurrentSound (p10B8B): only caller PlayCurrentSound (c7), whose body returns at the g_soundReady guard with sound off, so this load never runs.
- `0x10F91` InitDigitalDriver (p10B8B): RunGame's switch, no case for 15; g_soundReady (0xB8EE4) is set only here.
- `0x1104B` SetSoundSlotPan (p10B8B): PlaySoundEffect, after the guard.
- `0x1106B` SetRandomSoundSlotVolume (p10B8B): PlaySoundEffect, after the guard.

## (b) No caller, dead code, VESA, error path, or an emulator limit (74)

### b1 No call anywhere (dead code of the game and of the linked libraries)

- `0x17797` CompareShipToPlayerUnk (p17797): no call and no address in the binary.
- `0x17BC1` IsShipFasterThanPlayer (p17797): no call and no address.
- `0x1B10F` DrawForwardView (p1B10F): no call; the 3D view is drawn by DrawVisibleObjects (0x1555D).
- `0x2D295` DoNothing2Unk (p2CF5E): no call; the body is empty.
- `0x2DA69` AdvanceCannonPanelUnk (p2CF5E): no call.
- `0x2E212` RollBroadsideHit (p2E212): no call.
- `0x31D8D` LoadSetupConfig (p31CCE): no call (it would read setup.cfg).
- `0x348FE` GetTotalTonsFloat (p33DAB): no call.
- `0x35745` ? (p35046): no call; no name in the symbols.
- `0x357C8` GetMatrixCellUnk (p35046): no call.
- `0x3C4F0` ? (p3C518): no call; no name (a small routine of the tavern part).
- `0x3C4FA` ? (p3C518): no call; no name.
- `0x3C504` ? (p3C518): no call; no name.
- `0x3C50E` ? (p3C518): no call; no name.
- `0x5A4F4` PassValueUnk (p598AF): no call; returns its argument.
- `0x60D44` GainHelmsmanSkill (p6010D): no call and no address (the note in game.csv says the same).
- `0x620FD` DecodeRleFrame (p60F90): no call.
- `0x621A3` SplitOffset640Unk (p60F90): no call.
- `0x62382` AddAnimPalette (p62382): no call.
- `0x6433E` DrawTelescopeBackdropUnk (p636B6): no call.
- `0x67C02` DrawTallTerrainColumns (p672CE): no call.
- `0x67D85` DrawShotSpriteMirroredUnk (p672CE): no call (mirror of DrawShotSpriteUnk, which is (c)).
- `0x67EAD` DrawShipSpriteMirroredUnk (p672CE): no call.
- `0x68635` MakeFileName (p672CE): no call.
- `0x686EF` SaveScreenToPcx (p68664): no call; a screenshot writer that no key reaches.
- `0x68664` WritePcxScanLine (p68664): only caller SaveScreenToPcx, which has no caller.
- `0x694DE` GetScreenPixel (p68664): only caller SaveScreenToPcx, which has no caller.
- `0x68E40` AllocBufr1Surface (p68664): no call.
- `0x68E62` LoadRawSurface (p68664): no call.
- `0x69089` CopyScreenRectToSurface (p68664): no call.
- `0x69159` CopySurfaceRectToScreenTransparent (p68664): no call.
- `0x69222` CopyScreenRectToSurfaceTransparent (p68664): no call.
- `0x694BB` PutScreenPixelTransparent (p68664): no call.
- `0x694FE` CopyPackedRectToScreenTransparent (p68664): no call.
- `0x697A1` CopyPackedRectToSurfaceTransparent (p68664): no call.
- `0x6949C` PutScreenPixel (p68664): only caller DrawVgaLine, which has no live caller.
- `0x69BE0` DrawVgaLine (p699F9): only caller DrawVgaRectOutline, which has no caller.
- `0x69DFB` DrawVgaRectOutline (p699F9): no call.
- `0x69DCB` FillVgaSpan (p699F9): only caller FillVgaRect, which has no call.
- `0x69E6B` FillVgaRect (p699F9): no call.
- `0x69EE4` PlotOpaquePixel (p699F9): no call.
- `0x69F4D` CopyPixel (p699F9): no call.
- `0x69F95` CopyOpaquePixel (p699F9): no call.
- `0x6A671` MeasureTextWidth (p699F9): no call.
- `0x6A8E9` DrawTextHighlightUnk (p699F9): no call.
- `0x6AF45` PutSpriteColor (p6AD8F): no call.
- `0x6B10E` SetSpriteDataPointers (p6AD8F): no call.
- `0x6B170` CopyClippedRectToVga (p6AD8F): no call.
- `0x6B1B0` GetFileSize (p6AD8F): no call.
- `0x6B7B3` SaveRect (p6AD8F): no call.
- `0x6B834` ShowTextBox (p6AD8F): no call.
- `0x6BAA9` SetMousePosition (p6AD8F): no call.
- `0x6BAF3` SetMouseBounds (p6AD8F): no call.
- `0x6BDC5` FlipVideoPages (p6AD8F): no call.
- `0x6BDED` HoldPaletteUnk (p6AD8F): no call.
- `0x6BE02` ReleasePaletteUnk (p6AD8F): no call.
- `0x6BE17` ClearPaletteRangeFlagUnk (p6AD8F): no call.
- `0x6BE42` SetPaletteRangeFlagUnk (p6AD8F): no call.
- `0x6BE6F` DefinePaletteRange (p6AD8F): no call.
- `0x6BF49` RequestPaletteUpdate (p6AD8F): no call.
- `0x6BF5E` ApplyDirtyPalette (p6AD8F): no call.
- `0x6BFDF` ApplyPaletteEntry (p6AD8F): no call.
- `0x6C05C` MarkPaletteEntryDirty (p6AD8F): no call.
- `0x6C089` DefinePaletteEntry (p6AD8F): no call.

### b2 Called only when a flag or record that nothing live sets is nonzero

- `0x62198` CallSequenceHookUnk (p60F90): PlayAnimation calls it only when hookFlagUnk is nonzero, and all three
  PlayAnimation call sites (0x32DCD and 0x32E2C in p31CCE, 0x57E33 in p57DE7) pass 0 in ECX.
- `0x68045` StepPaletteCycleUnk (p672CE): HandleTimerInterrupt calls it only for an armed cycle record;
  InstallInterruptHandlers (0x688A5) clears all records, and the only writers that arm them are the no-caller
  palette functions of b1.
- `0x68237` StepPaletteFadeUnk (p672CE): the same, for an armed fade record.
- `0x6803A` MarkLockedCodeStartUnk (p672CE): an address only: InitMouse takes it (`mov eax, 0x6803A`) as the start of
  the DPMI lock region; it is never called.
- `0x6C144` ? (p6AD8F): an address only: InitMouse takes it (`mov edx, 0x6C144`) as the end of that region; never called.

### b3 VESA (the emulator stops on INT 10h AX=4Fxx)

- `0x68BC5` SetVesa640x480Mode (p68664): no call; INT 10h AX=4F02h.
- `0x68C0C` SetVesaBank (p68664): no call; INT 10h AX=4F05h.

### b4 Error exits (reached only on a bad file or a bad sprite)

- `0x68BF5` SetTextMode (p68664): called by LoadLbm and LoadPartialLbm before their error messages.
- `0x6B81C` ExitWithError (p6AD8F): prints a message and exits with code 1. Its live caller PutSprite uses it on an
  error branch (not traced in full); PutSpriteColor, the other caller, has no caller itself.

### b5 Emulator limit, not the game

- `0x6847F` HandleKeyboardInterrupt (p672CE): the INT 9 handler, installed by InstallInterruptHandlers (0x68935). The real
  keyboard calls it for each key; the emulator never delivers IRQ 1 (keys come only through INT 21h), so no replay
  can reach it.

## (c) Reachable by playing, or by a command-line option (54)

The scene names are the replays that were made for them.

### c1 Cabin: repair and rations (scene `cabin-stores`)

- `0x2C450` RepairShipIfSupplies (p2BD43): the cabin hotspot Repair ship, x 236 to 264, y 102 to 112 (RunCabinScreen,
  p22820). It runs the repair only when g_player.planks (0xB8B3C) or g_player.sailcloth (0xB8B40) is nonzero.
- `0x447FA` RunRepairScreen (p44403): RepairShipIfSupplies tail-jumps to it when the repair applies.
- `0x44403` DrawRepairPanel (p44403): called by RunRepairScreen.
- `0x5E567` RunRationsScreen (p5DB71): the cabin hotspot Rations, x 230 to 272, y 117 to 132 (RunCabinScreen).
- `0x5DBBC` DrawRationsScreen (p5DB71): called by RunRationsScreen.
- `0x5DB71` CopyRationLevelName (p5DB71): called by DrawRationsScreen for each row.
- `0x64320` SingularizeWord (p636B6): called by DrawRationsScreen (and by RunShipHail); it drops the last letter when the count is 1 or less.

### c2 Passing ships: hail and sighting (scenes `passing-hail`, `sighting-question`)

- `0x643E0` RunShipHail (p643E0): UpdatePassingShip (0x50BC2) calls it for a ship within 3 cells (d < 4) when its request
  byte (combatSlotUnk, 0xAFEC1) is not -1, g_inCombat (0x97362) is 0 and g_inVoyageLeg (0x9733B) is 0.
- `0x4FB37` AskInvestigateShip (p4EC20): UpdatePassingShip calls it for a ship within 11 cells (d < 12) when
  g_inVoyageLeg is 1, sightingPendingUnk (0xAFEC0) is 1 and useAltSpeedUnk (0xAFD53) is 0.

### c3 Shipyard (scene `commission-ship`)

- `0x4BC31` OfferCommissionShip (p4B02E): RunDockMenu's BUY SHIP box (x 193 to 239, y 41 to 55) when g_shipOfferCount
  (0x973FA) is below 1; it shows "Sorry captain, no ships available" with COMMISSION SHIP (x 81 to 159, y 31 to 45) and DONE (x 161 to 239, y 31 to 45).
- `0x49B13` RunShipyard (p49631): COMMISSION SHIP of OfferCommissionShip, or the box x 61 to 154, y 95 to 108 of
  RunBuyShipScreen (p4A489) after BUY SHIP with offers.
- `0x48E8F` DrawCommissionPriceList (p48650): called by RunShipyard.
- `0x49631` ConfirmShipPurchase (p49631): a ship type row of RunShipyard (x 11 to 25, six rows 16 px high from y 27).
- `0x3258B` RefuseShipSale (p31CCE): ConfirmShipPurchase when g_player.rank (0xB8D1C) is below 1 for types 2 to 5.
- `0x493FD` DrawCommissionConfirm (p48650): ConfirmShipPurchase's price panel: YES at x 107 to 152, NO at x 157 to 202,
  y 121 to 134.
- `0x4956A` TryCommissionShip (p48650): YES with enough gold (g_player.gold, 0xB8A38): it stores the order
  (0xB0788 type, 0xB0789 port, the months at 0xB078D) and sets g_shipOnOrder.
- `0x4A3A5` ApplyShipTypeStats (p49631): ReceiveCommissionedShip (0x4B02E) when the port is g_commission.port (0xB0789)
  and the months are 0 (the SellShipAtDock path, not traced in full).

### c4 Plunder (scene `plunder-strand`)

- `0x58703` ChooseStrandedPassengers (p57DE7): RunPlunderScreen's STRAND box (x 162 to 192, y 180 to 194) when
  g_player.passengerCount (0xB8B37) is above 0.
- `0x584E6` DrawStrandChoices (p57DE7): called by ChooseStrandedPassengers.

### c5 Combat endings (scene `combat-endings`)

- `0x54C51` CanShipBoardPlayer (p53F70): RunAutoCombat's boarding test for an enemy ship (not traced in full).
- `0x5504C` ShowNoCrewEnding (p53F70): RunAutoCombat's round check when the crew sum (apprentices 0xB8B02, sailors
  0xB8B0A, soldiers 0xB8B06) is below 1; the run then quits to DOS.
- `0x55E8E` ShowBoatSunkMessage (p55304): RunAutoCombat's sunk-ship branch (not traced in full).
- `0x55304` ShowCaptainSinkEnding (p55304): AnimateShipSinking's end, after ReplaceLostShip(0) finds no spare ship.
- `0x554DE` AnimateShipSinking (p55304): ReplaceLostShip (0x55613) with parameter 0 and no replacement ship.
- `0x66D52` CopyPictureRect (p65EC8): AnimateShipSinking, to scroll the sinking picture.

### c6 Storm (scene `storm-attack`)

- `0x18B64` RollStormAttack (p18B64): SailRoute (0x1B58B) calls it each tick while g_encounter.active (0xB8EC0) is set;
  it attacks only in a storm (g_stormActive, 0x97377) once g_stormRollCountUnk (0x97416) has passed 350.

### c7 Voyage messages (scene `voyage-messages`)

- `0x5EC8E` ShowCurrentRationsMessage (p5DB71): UpdateCrewTurn when ClampRationLevels (0x5E34C) returns nonzero (its message says the supplies
  cannot meet the rations; the test itself is not traced); shown at once, or queued as event 0x64 during a leg.
- `0x5ED14` ShowCrewComplaintMessage (p5DB71): UpdateCrewTurn when g_player.morale (0xB8B20) is 11 to 26.
- `0x5EE3B` ShowMutinyMessage (p5DB71): RollMutiny (0x5FAC8) when morale is 10 or below and its roll misses the mutiny
  (the mutiny chance is 10 times (11 minus morale) per cent).
- `0x5F0CA` WarnUnchartedWaters (p5EF03): SailRoute's CheckUnchartedEventUnk (0x19FE3) sets event 0x6A on a leg outside
  every owned chart rectangle while g_unchartedEventUnk (0x9741F) is 0.
- `0x5F16C` WarnShortCrewForSails (p5EF03): SailRoute sets event 0x6B on a leg when apprentices + 2 x (sailors + soldiers)
  is below the class's sail-crew need (byte at 0xAFCA4 + class x 22).
- `0x1109C` PlayCurrentSound (p10B8B): RunVoyage's helm click (x 99 to 122, y 135 to 181).
  The call is new here; the body returns with sound off.

### c8 Ship collision (scene `ship-collision`)

- `0x163AF` ResolveShipEncounterUnk (p163AF): RunVoyage when the sea cell ahead holds a ship code 100 to 109 (100 plus the
  ship's slot); the player bounces back two steps and the collision sound plays.
- `0x162BB` GetLevelFactorUnk (p1555D): called by ResolveShipEncounterUnk for its damage factor.

### c9 Battle and sea view (scene `battle-view`)

- `0x2DE74` SelectAmmunitionType (p2CF5E): RunVoyage's ammo box (x 40 to 90, y 129 to 136) in combat (g_inCombat is 1)
  when round, chain or grape ammo (0xB8BA4, 0xB8BA8, 0xB8BAC) is above 0.
- `0x2E410` ShowAmmoMessage (p2E212): the same box with no ammo ("Out of ammo!"), and FireCannonBattery.
- `0x2DC6A` DrawAmmunitionMenu (p2CF5E): called by SelectAmmunitionType.
- `0x2EF4E` FireShipBattery (p2E212): FireShipBroadside (0x4F91C) for a battery whose reload byte (0xAFDE7 + battery x 13 +
  ship x 469) is 0 while the ship's side state (0xAFEEA) is 1 or 2.
- `0x4DE34` ReleaseBatteryCrewUnk (p4DCFE): AssignShipCrew (0x4DF11) when an enemy battery needs more crew than it has
  (not traced in full).
- `0x67CE3` DrawShotSpriteUnk (p672CE): DrawVisibleObjects (0x1555D) for each cannon shot in flight.
- `0x67C5F` DrawSpriteColumn (p672CE): called by DrawShotSpriteUnk.
- `0x2F737` DrawShipDamageChar (p2F483): HandleSeaViewClick (0x2559B) on a ship under the sight (g_targetCode 100 to 109)
  in the forward band, during combat (g_inCombat is 1).
- `0x2F744` DrawShipDamage (p2F483): DrawShipDamageChar falls through into it.
- `0x67FB2` DrawMirroredSprite (p672CE): HandleSeaViewClick's sea-view branch (not traced in full).

### c10 Port: spawn, news, upgrade (scenes `spawn-upgrade`, `port-popup`; news in `port-spawn-news`)

The three rows below marked REACHED are reached by `spawn-upgrade`. PlacePortPopup (0x29E7A) is reached by `port-popup`, at sea
in the list of Browse charts.

- `0x4EA10` SpawnShipGroup (p4DF11) REACHED (spawn-upgrade): RunPortScreen on leaving port, only when g_tavernOutcomeUnk (0xB8EE1) is 0 or 1;
  it is -1 after each port pass.
- `0x4E4E4` InitShipNearPlayer (p4DF11) REACHED (spawn-upgrade): SpawnShipGroup, once for each new ship.
- `0x3A1DB` DrawNewsPage (p3985E): RunDockmasterNews when a nation relation (g_nationRelation, 0xB04AC + 5 x row + column)
  differs from g_lastNationRelation (0xB04DC + the same index) and is not 0.
- `0x42F23` UpgradeAllAtPort (p42931) REACHED (spawn-upgrade): RunOutfitScreen's UPGRADE ALL box (x 53 to 115, y 161 to 175) when some quality is
  below the port's limit and DAT_000b04f4 is -1 (the meaning of that byte is not traced).

### c11 Options, keys and saving (scene `system-menus`)

- `0x636B6` AskOverwriteSave (p636B6): RunSaveScreen on a slot that is used (slot 1 at y 28 to 39, x 39 to 281).
- `0x31CF0` LoadPDelayTable (p31CCE): the command-line option `-p` (RunGame) reads pdelay.txt.
- `0x31D44` Load4DelayTable (p31CCE): the command-line option `-4` reads 4delay.txt.
- `0x3671F` WaitForKey (p35C67): HandleKeyPress on `p` or `P` on any screen whose loop calls it.

### c12 Reachable, but no scene in this set

- `0x1D901` ConfirmQuitToDos (p1D685): HandleKeyPress on Alt+X (a 0 byte then '-'). The replay syntax cannot send a 0 byte
  followed by '-', so no replay can reach it.
- `0x622E3` FadePalette (p60F90): ApplySequencePalette when a sequence record's bytes +8, +10, +11 and +12 are all 0 and the
  previous palette index is valid. The record is not identified; only PlayIntro (0x32D42) and ShowEndingAndQuit
  (0x57DE7) call PlayAnimation.
