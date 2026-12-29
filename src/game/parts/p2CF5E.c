/* Part p2CF5E of the area game: the cabin's log menu, the sea-cell event roll, the cannon battery cells, the
 * cannon panel phase, the ammunition menu and its selection loop. The original is the code at 0x2CF5E to
 * 0x2E211 (seven functions; part p2E212 starts at the next byte).
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0002CF5E */
void RunCabinLogMenu(void)
{
    DrawLogMenu();
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0x60 && g_mouseYInt > 0x17 && g_mouseXInt < 0x70 && g_mouseYInt < 0x27
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x60, 0x17, 2, 2, 4);
            DrawText("Trading Log", g_messageArea, g_drawSurface, 0x74, 0x1b, NULL, 0);
            DrawLogMenu();
            ShowTradingLogPage(0, 0);
        } else if (g_mouseXInt > 0x60 && g_mouseYInt > 0x28 && g_mouseXInt < 0x70 && g_mouseYInt < 0x38
                   && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x60, 0x28, 2, 2, 4);
            DrawText("Journal", g_messageArea, g_drawSurface, 0x74, 0x2c, NULL, 0);
            DrawLogMenu();
            ShowTradingLogPage(1, 0);
        } else if (g_mouseXInt > 0x60 && g_mouseYInt > 0x39 && g_mouseXInt < 0x70 && g_mouseYInt < 0x49
                   && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x60, 0x39, 2, 2, 4);
            DrawText("Events Log", g_messageArea, g_drawSurface, 0x74, 0x3d, NULL, 0);
            DrawLogMenu();
            ShowTradingLogPage(2, 0);
        } else if (g_mouseXInt > 0x60 && g_mouseYInt > 0x4a && g_mouseXInt < 0x70 && g_mouseYInt < 0x5a
                   && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x60, 0x4a, 2, 2, 4);
            DrawText("Crew Log", g_messageArea, g_drawSurface, 0x74, 0x4e, NULL, 0);
            DrawLogMenu();
            ShowTradingLogPage(3, 0);
        } else if (g_mouseXInt > 0x60 && g_mouseYInt > 0x5b && g_mouseXInt < 0x70 && g_mouseYInt < 0x6b
                   && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x60, 0x5b, 2, 2, 4);
            DrawText("Records Log", g_messageArea, g_drawSurface, 0x74, 0x5f, NULL, 0);
            DrawLogMenu();
            ShowTradingLogPage(4, 0);
        } else if (g_mouseXInt > 0x8e && g_mouseYInt > 0x72 && g_mouseXInt < 0xbe && g_mouseYInt < 0xe6
                   && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            LoadPaletteFile(g_palette, "cabin.pal");
            DrawLogMenu();
            FadeInPalette(g_palette, 0);
            return;
        } else {
            g_buttonHeld = 1;
        }
    }
}

/* FUNCTION: HST 0x0002D295 */
void DoNothing2Unk(void)
{
}

/* FUNCTION: HST 0x0002D2A0 */
/* The hull-damage loops reuse the parameter as their counter, as the original does. */
int HandleSeaCellEventUnk(int cellCode)
{
    int result;

    result = 0;
    if (cellCode == 0x17) {
        g_inZoneUnk = 1;
    } else if (cellCode == 0x15) {
        g_seaEventCountUnk++;
        if (g_seaEventCountUnk > 20) {
            g_seaEventCountUnk = 0;
            if (g_player.helmsmanSkill * 0.75 + 20.0 < RandomBelow(100)) {
                PlaySoundEffect(0x21);
                CopySurfaceRect(g_drawSurface, 0, 10, 0x140, 0x7d, g_drawSurface, 0, 0);
                ShowSurface(g_drawSurface);
                SetActiveEvent(2);
                result = 1;
                for (cellCode = 0; cellCode < 12; cellCode++) {
                    if (RandomBelow(3) == 1)
                        g_player.lowerHullDamage[cellCode] += 1;
                    if (cellCode == 0 || cellCode == 1 || cellCode == 11)
                        g_player.lowerHullDamage[cellCode]++;
                    if (g_player.lowerHullDamage[cellCode] > 100)
                        g_player.lowerHullDamage[cellCode] = 100;
                }
            }
        }
    } else if (cellCode == 0x16) {
        g_seaEventCountUnk++;
        if (g_seaEventCountUnk > 20) {
            g_seaEventCountUnk = 0;
            if (RandomBelow(100) > (g_player.helmsmanSkill >> 1) + 45) {
                PlaySoundEffect(0x21);
                CopySurfaceRect(g_drawSurface, 0, 10, 0x140, 0x7d, g_drawSurface, 0, 0);
                ShowSurface(g_drawSurface);
                SetActiveEvent(3);
                result = 1;
                for (cellCode = 0; cellCode < 12; cellCode++) {
                    if (RandomBelow(3) == 1)
                        g_player.lowerHullDamage[cellCode] += 1;
                    if (cellCode == 0 || cellCode == 1 || cellCode == 11)
                        g_player.lowerHullDamage[cellCode]++;
                    if (g_player.lowerHullDamage[cellCode] > 100)
                        g_player.lowerHullDamage[cellCode] = 100;
                }
            }
        }
    }
    RevealNearbyPorts();
    if (g_inVoyageLeg == 0)
        DrawPlayerShipStatus();
    return result;
}

/* FUNCTION: HST 0x0002D49F */
void DrawCannonBatteries(void)
{
    char cells[8];
    char pos;
    char zero;
    char neg;
    int i;

    switch (g_hudModeUnk) {
    case 0:
        pos = neg = zero = 0;
        if (g_playerBatteries[4].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[4].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[4].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[5].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[5].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[5].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[6].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[6].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[6].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[7].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[7].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[7].reloadTicksLeft == 0)
            zero++;
        if (pos == 0) {
            cells[4] = 0;
        } else if (pos > 0 && zero > 0) {
            cells[4] = 2;
        } else if (pos == 0 && zero == 0 && neg > 0) {
            cells[4] = 6;
        } else if (pos > 0 && zero == 0) {
            cells[4] = 4;
        }
        PutSprite(cells[4], g_cannonSprites0Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        pos = neg = zero = 0;
        if (g_playerBatteries[0].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[0].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[0].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[1].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[1].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[1].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[2].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[2].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[2].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[3].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[3].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[3].reloadTicksLeft == 0)
            zero++;
        if (pos == 0)
            cells[0] = 0;
        if (pos > 0 && zero > 0)
            cells[0] = 2;
        if (pos == 0 && zero == 0 && neg > 0)
            cells[0] = 6;
        if (pos > 0 && zero == 0)
            cells[0] = 4;
        PutSprite(cells[0] + 1, g_cannonSprites0Unk, g_drawSurface, 0x41, 0x8a, NULL);
        break;
    case 1:
        pos = neg = zero = 0;
        if (g_playerBatteries[4].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[4].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[4].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[5].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[5].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[5].reloadTicksLeft == 0)
            zero++;
        if (pos == 0)
            cells[4] = 0;
        if (pos > 0 && zero > 0)
            cells[4] = 2;
        if (pos == 0 && zero == 0 && neg > 0)
            cells[4] = 6;
        if (pos > 0 && zero == 0)
            cells[4] = 4;
        PutSprite(cells[4], g_cannonSprites1Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        pos = neg = zero = 0;
        if (g_playerBatteries[0].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[0].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[0].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[1].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[1].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[1].reloadTicksLeft == 0)
            zero++;
        if (pos == 0)
            cells[0] = 0;
        if (pos > 0 && zero > 0)
            cells[0] = 2;
        if (pos == 0 && zero == 0 && neg > 0)
            cells[0] = 6;
        if (pos > 0 && zero == 0)
            cells[0] = 4;
        PutSprite(cells[0] + 1, g_cannonSprites1Unk, g_drawSurface, 0x41, 0x8a, NULL);
        pos = neg = zero = 0;
        if (g_playerBatteries[6].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[6].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[6].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[7].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[7].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[7].reloadTicksLeft == 0)
            zero++;
        if (pos == 0)
            cells[6] = 0;
        if (pos > 0 && zero > 0)
            cells[6] = 2;
        if (pos == 0 && zero == 0 && neg > 0)
            cells[6] = 6;
        if (pos > 0 && zero == 0)
            cells[6] = 4;
        PutSprite(cells[6], g_cannonSprites1Unk, g_drawSurface, 0x2d, 0x9e, NULL);
        pos = neg = zero = 0;
        if (g_playerBatteries[2].reloadTicksLeft > 0)
            pos = 1;
        if (g_playerBatteries[2].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[2].reloadTicksLeft == 0)
            zero++;
        if (g_playerBatteries[3].reloadTicksLeft > 0)
            pos++;
        if (g_playerBatteries[3].reloadTicksLeft < 0)
            neg++;
        if (g_playerBatteries[3].reloadTicksLeft == 0)
            zero++;
        if (pos == 0)
            cells[2] = 0;
        if (pos > 0 && zero > 0)
            cells[2] = 2;
        if (pos == 0 && zero == 0 && neg > 0)
            cells[2] = 6;
        if (pos > 0 && zero == 0)
            cells[2] = 4;
        PutSprite(cells[2] + 1, g_cannonSprites1Unk, g_drawSurface, 0x41, 0x9e, NULL);
        break;
    case 2:
        for (i = 0; i < 8; i++) {
            if (g_playerBatteries[i].reloadTicksLeft > 0)
                cells[i] = 4;
            if (g_playerBatteries[i].reloadTicksLeft < 0)
                cells[i] = 6;
            if (g_playerBatteries[i].reloadTicksLeft == 0)
                cells[i] = 0;
        }
        PutSprite(cells[4], g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        PutSprite(cells[0] + 1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x8a, NULL);
        PutSprite(cells[5], g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x94, NULL);
        PutSprite(cells[1] + 1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x94, NULL);
        PutSprite(cells[6], g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x9e, NULL);
        PutSprite(cells[2] + 1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x9e, NULL);
        PutSprite(cells[7], g_cannonSprites2Unk, g_drawSurface, 0x2d, 0xa8, NULL);
        PutSprite(cells[3] + 1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0xa8, NULL);
        break;
    }
}

/* FUNCTION: HST 0x0002DA69 */
void AdvanceCannonPanelUnk(void)
{
    g_hudModeUnk = g_hudModeUnk + 1;
    if (g_hudModeUnk == 3)
        g_hudModeUnk = 0;
    switch (g_hudModeUnk) {
    case 0:
        PutSprite(0, g_cannonSprites0Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        PutSprite(1, g_cannonSprites0Unk, g_drawSurface, 0x41, 0x8a, NULL);
        break;
    case 1:
        PutSprite(0, g_cannonSprites1Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        PutSprite(1, g_cannonSprites1Unk, g_drawSurface, 0x41, 0x8a, NULL);
        PutSprite(0, g_cannonSprites1Unk, g_drawSurface, 0x2d, 0x9e, NULL);
        PutSprite(1, g_cannonSprites1Unk, g_drawSurface, 0x41, 0x9e, NULL);
        break;
    case 2:
        PutSprite(0, g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x8a, NULL);
        PutSprite(1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x8a, NULL);
        PutSprite(0, g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x94, NULL);
        PutSprite(1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x94, NULL);
        PutSprite(0, g_cannonSprites2Unk, g_drawSurface, 0x2d, 0x9e, NULL);
        PutSprite(1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0x9e, NULL);
        PutSprite(0, g_cannonSprites2Unk, g_drawSurface, 0x2d, 0xa8, NULL);
        PutSprite(1, g_cannonSprites2Unk, g_drawSurface, 0x41, 0xa8, NULL);
        break;
    }
}

/* FUNCTION: HST 0x0002DC6A */
void DrawAmmunitionMenu(void)
{
    char buf[8];

    DrawPanel(0x48, 0, 0xb, 7, 1);
    DrawText("Select Ammunition type", g_messageArea, g_drawSurface, 0x5a, 0xa, NULL, 0);
    if (g_player.roundAmmo > 0) {
        DrawSmallPanel(0x5a, 0x1e, 2, 2, 3);
        DrawText("Round", g_messageArea, g_drawSurface, 0x6e, 0x22, NULL, 0);
        sprintf(buf, "%d", g_player.roundAmmo);
        DrawText(buf, g_messageArea, g_drawSurface, 0xaa, 0x22, NULL, 0);
    }
    if (g_player.chainAmmo > 0) {
        DrawSmallPanel(0x5a, 0x2e, 2, 2, 3);
        DrawText("Chain", g_messageArea, g_drawSurface, 0x6e, 0x32, NULL, 0);
        sprintf(buf, "%d", g_player.chainAmmo);
        DrawText(buf, g_messageArea, g_drawSurface, 0xaa, 0x32, NULL, 0);
    }
    if (g_player.grapeAmmo > 0) {
        DrawSmallPanel(0x5a, 0x3e, 2, 2, 3);
        DrawText("Grape", g_messageArea, g_drawSurface, 0x6e, 0x42, NULL, 0);
        sprintf(buf, "%d", g_player.grapeAmmo);
        DrawText(buf, g_messageArea, g_drawSurface, 0xaa, 0x42, NULL, 0);
    }
    DrawSmallPanel(0x88, 0x52, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0x8e, 0x58, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0002DE74 */
void SelectAmmunitionType(void)
{
    char done;

    done = 0;
    DrawAmmunitionMenu();
    PlayDigiClip("pv06.raw", g_player.nation);
    while (!done) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0x88 && g_mouseYInt > 0x52 && g_mouseXInt < 0xb8 && g_mouseYInt < 0x62
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x88, 0x52, 6, 2, 4);
            DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0x8e, 0x58, NULL, 0);
            ShowSurface(g_drawSurface);
            return;
        }
        if (g_mouseXInt > 0x5a && g_mouseYInt > 0x1e && g_mouseXInt < 0x6a && g_mouseYInt < 0x2e
            && g_player.roundAmmo != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x5a, 0x1e, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x5a, 0x1e, 2, 2, 3);
            if (g_player.roundAmmo > 0) {
                if (g_player.ammoType != 0)
                    PlayDigiClip("pv35.raw", g_player.nation);
                g_player.ammoType = 0;
                done = 1;
            }
        } else if (g_mouseXInt > 0x5a && g_mouseYInt > 0x2e && g_mouseXInt < 0x6a && g_mouseYInt < 0x3e
                   && g_player.chainAmmo != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x5a, 0x2e, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x5a, 0x2e, 2, 2, 3);
            if (g_player.chainAmmo > 0) {
                if (g_player.ammoType != 1)
                    PlayDigiClip("pv35.raw", g_player.nation);
                g_player.ammoType = 1;
                done = 1;
            }
        } else if (g_mouseXInt > 0x5a && g_mouseYInt > 0x3e && g_mouseXInt < 0x6a && g_mouseYInt < 0x4e
                   && g_player.grapeAmmo != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x5a, 0x3e, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x5a, 0x3e, 2, 2, 3);
            if (g_player.grapeAmmo > 0) {
                if (g_player.ammoType != 2)
                    PlayDigiClip("pv35.raw", g_player.nation);
                g_player.ammoType = 2;
                done = 1;
            }
        } else {
            g_buttonHeld = 1;
        }
    }
}
