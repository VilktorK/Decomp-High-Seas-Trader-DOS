/* Part p52BF9 of the area game (unit u4DE34): the boarding fight (RunBoarding, 0x52BF9). A 510-byte data block at
 * 0x538A3 lies behind it (see the notes).
 */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>

#include "hst.h"

/* turn is the side that strikes next; at the start it says whether the enemy boards. Every jump to the settle block
 * behind the round loop ends the fight. */
/* FUNCTION: HST 0x00052BF9 */
void RunBoarding(int shipIndex, char turn)
{
    char paused;
    char autoFight;
    char boarded;
    char result;
    char lost;
    char waitShown;
    char escaped;
    unsigned int ticks;
    int arms;
    int i;

    paused = 0;
    autoFight = 0;
    boarded = turn;
    result = -1;
    ticks = 0;
    escaped = 0;
    waitShown = 0;
    lost = 0;
    ShapeCursor(0);
    g_player.boardingApprenticeCount = 0;
    g_player.boardingSailorCount = 0;
    g_player.boardingSoldierCount = 0;
    g_ships[shipIndex].armedApprenticeCount = 0;
    g_ships[shipIndex].armedSailorCount = 0;
    g_ships[shipIndex].armedSoldierCount = 0;

    arms = g_player.smallArms;
    for (i = 0; i < g_player.soldierCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingSoldierCount++;
    }
    for (i = 0; i < g_player.sailorCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingSailorCount++;
    }
    for (i = 0; i < g_player.apprenticeCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingApprenticeCount++;
    }
    arms = g_ships[shipIndex].smallArms;
    for (i = 0; i < g_ships[shipIndex].soldierCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipIndex].armedSoldierCount++;
    }
    for (i = 0; i < g_ships[shipIndex].sailorCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipIndex].armedSailorCount++;
    }
    for (i = 0; i < g_ships[shipIndex].apprenticeCount; i++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipIndex].armedApprenticeCount++;
    }

    FadeOutPalette(5);
    g_ships[shipIndex].useAltSpeedUnk = 1;
    g_ships[shipIndex].engageTicksUnk = 750;
    if (turn == 0)
        OpenAnimStream("brd2.fuz", g_telescopeImage, g_sceneImage);
    else
        OpenAnimStream("brd3.fuz", g_telescopeImage, g_sceneImage);
    LoadPaletteFile(g_palette, "brdanim.pal");
    g_boardImage = LoadPartialLbm("board02.lbm", 0x7a, 0);
    DrawBattleStatusPanel(shipIndex, boarded);
    PlayMusic("board2.xmi");
    FadeInPalette(g_palette, 0);
    turn = 0;

    for (;;) {
        HW_PACE(60, 1);
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x80 && g_mouseYInt > 0x79 && g_mouseXInt < 0xc0 && g_mouseYInt < 0x91
                && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                if (boarded == 0) {
                    int playerCrew;
                    int shipCrew;
                    int roll;

                    CopySurfaceRect(g_boardImage, 0, 0x61, 0x40, 0x18, g_drawSurface, 0x80, 0x79);
                    DrawText("retreat", g_textFont, g_drawSurface, 0x88, 0x81, NULL, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawBattleStatusPanel(shipIndex, boarded);
                    DrawText("retreat", g_textFont, g_drawSurface, 0x88, 0x81, NULL, 0);
                    ShowSurface(g_drawSurface);
                    playerCrew = (g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount + g_player.boardingSailorCount + g_player.apprenticeCount + g_player.boardingApprenticeCount;
                    shipCrew = (g_ships[shipIndex].soldierCount + g_ships[shipIndex].armedSoldierCount) * 2 + g_ships[shipIndex].sailorCount + g_ships[shipIndex].armedSailorCount + g_ships[shipIndex].apprenticeCount + g_ships[shipIndex].armedApprenticeCount;
                    roll = RandomBelow(100) + 1;
                    if (roll > (shipCrew / playerCrew - 1) * 25) {
                        escaped = 1;
                        break;
                    }
                    DrawBattleStatusPanel(shipIndex, boarded);
                    DrawPanel(0, 0, 20, 6, 3);
                    DrawText("You are being boarded!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                    PlayDigiClip("pv13.raw", g_player.nation);
                    WaitForDoneButton(0x6e, 0x32);
                    CloseSoundStream();
                    boarded = 1;
                    CloseAnimStream();
                    OpenAnimStream("brd3.fuz", g_telescopeImage, g_sceneImage);
                } else {
                    DrawBattleStatusPanel(shipIndex, boarded);
                    CopySurfaceRect(g_boardImage, 0, 0x61, 0x40, 0x18, g_drawSurface, 0x80, 0x79);
                    DrawText("surrender", g_textFont, g_drawSurface, 0x86, 0x81, NULL, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawBattleStatusPanel(shipIndex, boarded);
                    DrawText("surrender", g_textFont, g_drawSurface, 0x86, 0x81, NULL, 0);
                    DrawPanel(0, 0, 20, 6, 3);
                    DrawText("You have been boarded!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                    DrawText("All is lost!", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
                    WaitForDoneButton(0x6e, 0x32);
                    /* The ship slots are empty after this, and the panel below draws the mouse row that DrawMouseCursor
                     * stored here as the ship's name. */
                    HW_LEAVE(g_leftShipText, g_mouseY);
                    ReplaceLostShip(1);
                    break;
                }
            }
            if (g_mouseXInt > 0x80 && g_mouseYInt > 0x91 && g_mouseXInt < 0xc0 && g_mouseYInt < 0xa9
                && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                paused = 1 - paused;
                if (paused) {
                    CopySurfaceRect(g_boardImage, 0, 0x61, 0x40, 0x18, g_drawSurface, 0x80, 0x91);
                    DrawText("pause", g_textFont, g_drawSurface, 0x8c, 0x99, NULL, 0);
                    ShowSurface(g_drawSurface);
                } else {
                    DrawBattleStatusPanel(shipIndex, boarded);
                    DrawText("pause", g_textFont, g_drawSurface, 0x8c, 0x99, NULL, 0);
                    ShowSurface(g_drawSurface);
                }
            }
            if (g_mouseXInt > 0x80 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xc0 && g_mouseYInt < 0xe9
                && autoFight == 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                autoFight = 1;
                CopySurfaceRect(g_boardImage, 0, 0x61, 0x40, 0x18, g_drawSurface, 0x80, 0xa9);
                DrawTextInColor(0x20, "auto", g_textFont, g_drawSurface, 0x90, 0xb1, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawBattleStatusPanel(shipIndex, boarded);
                DrawText("auto", g_textFont, g_drawSurface, 0x90, 0xb1, NULL, 0);
                ShowSurface(g_drawSurface);
            }
        }
        if (ticks % 3000 == 0) {
            AdvanceAnimFrame();
            DrawBattleStatusPanel(shipIndex, boarded);
        }
        if (paused == 0 && ticks == 3000 && autoFight == 0) {
            ticks = 0;
            result = ResolveBoardingRound(shipIndex, turn);
            AdvanceAnimFrame();
            DrawBattleStatusPanel(shipIndex, boarded);
            turn = 1 - turn;
            if (result == 0)
                break;
            result = ResolveBoardingRound(shipIndex, turn);
            DrawBattleStatusPanel(shipIndex, boarded);
            turn = 1 - turn;
            if (result == 1)
                break;
        }
        if (autoFight) {
            if (waitShown == 0) {
                DrawPanel(0, 0, 20, 6, 2);
                DrawText("Please wait...", g_textFont, g_drawSurface, 10, 10, NULL, 0);
                waitShown = 1;
            }
            ShowSurface(g_drawSurface);
            result = ResolveBoardingRound(shipIndex, turn);
            turn = 1 - turn;
            if (result == 0)
                break;
            result = ResolveBoardingRound(shipIndex, turn);
            turn = 1 - turn;
            if (result == 1)
                break;
        }
        if (paused == 0)
            ticks++;
        delay(g_delayTable[DELAY_BOARDING]);
    }

    DrawBattleStatusPanel(shipIndex, boarded);
    DrawPanel(0, 0, 20, 6, 3);
    if (result == 0 && escaped == 0) {
        if (boarded == 0) {
            DrawText("You boarded the enemy ship!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            AddDaringForShip(shipIndex);
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
            g_ships[shipIndex].shipType = 0xff;
            g_ships[shipIndex].useAltSpeedUnk = 0;
            g_activeShipCount--;
            PlayDigiClip("pv08.raw", g_player.nation);
        } else {
            AddDaringForShip(shipIndex);
            DrawText("You have successfully repelled", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            DrawText("the boarding party!", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
            PlayDigiClip("pv09.raw", g_player.nation);
            HW_SEA_CELL(g_ships[shipIndex].worldRow >> 6, g_ships[shipIndex].worldCol >> 6) = g_ships[shipIndex].savedSeaCellUnk;
            g_ships[shipIndex].shipType = 0xff;
            g_ships[shipIndex].useAltSpeedUnk = 0;
            g_activeShipCount--;
        }
    } else if (result == 1 && escaped == 0) {
        if (boarded == 0) {
            DrawText("You are being boarded!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            WaitForDoneButton(0x6e, 0x32);
            ReplaceLostShip(1);
            lost = 1;
        } else {
            DrawText("You have been boarded!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            DrawText("All is lost!", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
            PlayDigiClip("pv11.raw", g_player.nation);
            WaitForDoneButton(0x6e, 0x32);
            CloseSoundStream();
            ReplaceLostShip(1);
            lost = 1;
        }
    } else if (escaped) {
        DrawText("You untangle your rigging from the", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        DrawText("enemy vessel and sail away.", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
        PlayDigiClip("pv10.raw", g_player.nation);
    }
    if (lost == 0)
        WaitForDoneButton(0x6e, 0x32);
    if (lost == 0 && g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount < 1)
        ReplaceLostShip(1);
    if (result == 0 && boarded == 0)
        RunPlunderScreen(shipIndex);
    if (result == 0 && boarded == 1)
        RunPlunderScreen(shipIndex);
    free(g_boardImage);
    LoadLbm("buf4.lbm", g_sceneImage, 0);
    LoadShipClassImageUnk();
    if (g_stormActive) {
        LoadPaletteFile(g_palette, "storm.pal");
        LoadLbm("storm.lbm", g_seaViewImage, 0);
    } else {
        LoadPaletteFile(g_palette, "calm.pal");
        LoadLbm("calm.lbm", g_seaViewImage, 0);
    }
    CloseAnimStream();
    CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
    DrawHeadingIndicatorUnk(2);
    StepViewSprite(2);
    DrawWindLevelSprite();
    UpdateSeaScreen();
    ShowSurface(g_drawSurface);
    SetVgaPalette(g_palette);
    g_seaScreenDirty = 1;
}
