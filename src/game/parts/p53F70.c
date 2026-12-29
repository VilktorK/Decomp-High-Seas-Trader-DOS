/* Part p53F70 of the area game (unit u53F70): the autocombat screen (DrawAutocombatShipDamage, DrawAutocombatScreen),
 * the two boarding tests (CanShipBoardPlayer, CanPlayerBoardShip), the speed roll (ShipWinsSpeedRoll) and the two
 * endings (ShowNoCrewEnding, ShowBankruptcyEnding). The original is the code at 0x53F70 to 0x55303, with the
 * shared epilogue at 0x5AAA1.
 */
#include <conio.h>
#include <i86.h>

#include "hst.h"

/* The autocombat spot tables. Each entry is {sprite, x, y}: sprite is the frame of the damage or meter sprite,
 * x and y the place on the ship diagram (DrawAutocombatShipDamage). */

/* FUNCTION: HST 0x00053F70 */
void DrawAutocombatShipDamage(int shipSlot, int row, char empty)
{
    int wear;
    int condition;
    int hitSpots[12][3] = {{0, 281, 131}, {1, 266, 134}, {0, 266, 150}, {0, 266, 163}, {0, 266, 176}, {1, 266, 188},
                           {2, 276, 197}, {2, 308, 188}, {0, 316, 176}, {0, 316, 163}, {0, 316, 150}, {3, 299, 134}};
    int wearSpots[12][3] = {{8, 289, 144}, {9, 284, 146}, {10, 284, 151}, {10, 284, 163}, {10, 284, 175}, {11, 284, 187},
                            {12, 290, 194}, {13, 295, 187}, {10, 298, 175}, {10, 298, 163}, {10, 298, 151}, {14, 292, 146}};
    /* never used */
    int gunSpots[8][3] = {{3, 306, 150}, {3, 306, 162}, {3, 306, 174}, {3, 306, 186},
                          {4, 269, 150}, {4, 269, 162}, {4, 269, 174}, {4, 269, 186}};
    int condSpots[3][3] = {{6, 287, 151}, {6, 287, 163}, {6, 287, 175}};
    int mastSpots[3][3] = {{7, 291, 158}, {7, 291, 170}, {7, 291, 182}};
    int i;
    int level;

    if (empty == 0) {
        for (i = 0; i < 12; i++) {
            if (g_ships[shipSlot].sectorHitUnk[i] > 0) {
                level = GetDamageLevel(g_ships[shipSlot].sectorHitUnk[i]);
                if (i == 0 || i == 1 || i == 6 || i == 11)
                    PutSprite(hitSpots[i][0] + level * 4, g_damageSpritesUnk, g_drawSurface,
                              (hitSpots[i][1] - 0x109) + row * 0x35, hitSpots[i][2] - 0x52, NULL);
                else
                    PutSprite(hitSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                              row * 0x35 + (hitSpots[i][1] - 0x109), hitSpots[i][2] - 0x52, NULL);
            }
        }
        for (i = 0; i < 12; i++) {
            if (g_ships[shipSlot].sectorWearUnk[i] > 0) {
                wear = g_ships[shipSlot].sectorWearUnk[i];
                level = GetDamageLevel(wear);
                PutSprite(wearSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                          row * 0x35 + (wearSpots[i][1] - 0x109), wearSpots[i][2] - 0x52, NULL);
            }
        }
        for (i = 0; i < 3; i++) {
            if (g_ships[shipSlot].conditionUnk[i] > 0) {
                condition = g_ships[shipSlot].conditionUnk[i];
                level = GetDamageLevel(condition);
                PutSprite(condSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                          (condSpots[i][1] - 0x109) + row * 0x35, condSpots[i][2] - 0x52, NULL);
            }
        }
        for (i = 0; i < 3; i++) {
            if (g_ships[shipSlot].mastDamage[i] > 0) {
                level = GetDamageLevel(g_ships[shipSlot].mastDamage[i]);
                PutSprite(mastSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                          (mastSpots[i][1] - 0x109) + row * 0x35, mastSpots[i][2] - 0x52, NULL);
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            level = 3;
            if (i == 0 || i == 1 || i == 6 || i == 11)
                PutSprite(hitSpots[i][0] + level * 4, g_damageSpritesUnk, g_drawSurface,
                          (hitSpots[i][1] - 0x109) + row * 0x35, hitSpots[i][2] - 0x52, NULL);
            else
                PutSprite(hitSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                          (hitSpots[i][1] - 0x109) + row * 0x35, hitSpots[i][2] - 0x52, NULL);
        }
        for (i = 0; i < 12; i++)
            PutSprite(wearSpots[i][0] + 45, g_meterSpritesUnk, g_drawSurface,
                      (wearSpots[i][1] - 0x109) + row * 0x35, wearSpots[i][2] - 0x52, NULL);
        for (i = 0; i < 3; i++)
            PutSprite(condSpots[i][0] + 45, g_meterSpritesUnk, g_drawSurface,
                      (condSpots[i][1] - 0x109) + row * 0x35, condSpots[i][2] - 0x52, NULL);
        for (i = 0; i < 3; i++)
            PutSprite(mastSpots[i][0] + 45, g_meterSpritesUnk, g_drawSurface,
                      (mastSpots[i][1] - 0x109) + row * 0x35, mastSpots[i][2] - 0x52, NULL);
    }
}

/* FUNCTION: HST 0x0005446B */
void DrawAutocombatScreen(char phase)
{
    char text[8];
    int row;
    int i;
    int ammo;
    float goldBar;
    float crewBar;
    int crewTotal;

    row = -1;
    CopySurfaceRect(g_sceneImage, 0, 0, 0x140, 0x7e, g_drawSurface, 0, 0);
    if (phase == 0)
        DrawText("Calculating Autocombat...", g_textFont, g_drawSurface, 0xb8, 0x39, NULL, 0);
    else if (phase == 1) {
        DrawText("Autocombat completed.", g_textFont, g_drawSurface, 0xb8, 0x39, NULL, 0);
        WaitForCombatDoneButton(0xbe, 0x43);
        return;
    } else if (phase == 2) {
        DrawText("You have evaded!", g_textFont, g_drawSurface, 0xb8, 0x39, NULL, 0);
        WaitForCombatDoneButton(0xbe, 0x43);
        return;
    }
    for (i = 0; i < 3; i++) {
        row++;
        if (g_ships[i].useAltSpeedUnk != 1) {
            DrawAutocombatShipDamage(i, row, 1);
        } else {
            switch (g_ships[i].shipType) {
            case 0:
                DrawTextInColor(0x20, "FLUYT", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            case 1:
                DrawTextInColor(0x20, "CORVETTE", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            case 2:
                DrawTextInColor(0x20, "MERCHANT", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            case 3:
                DrawTextInColor(0x20, "FRIGATE", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            case 4:
                DrawTextInColor(0x20, "E. INDIAMAN", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            case 5:
                DrawTextInColor(0x20, "FOURTH-RATE", g_smallFont, g_drawSurface, row * 54 + 3, 0x29, NULL, 0);
                break;
            }
            if (g_ships[i].isPirate != 0) {
                DrawTextInColor(0x20, "PIRATES", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
            } else {
                switch (g_ships[i].nation) {
                case 0:
                    DrawTextInColor(0x20, "HOLLAND", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                case 1:
                    DrawTextInColor(0x20, "ENGLAND", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                case 2:
                    DrawTextInColor(0x20, "SPAIN", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                case 3:
                    DrawTextInColor(0x20, "FRANCE", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                case 4:
                    DrawTextInColor(0x20, "PORTUGAL", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                case 5:
                    DrawTextInColor(0x20, "NEUTRAL", g_smallFont, g_drawSurface, row * 54 + 3, 0x22, NULL, 0);
                    break;
                }
            }
            switch (g_ships[i].combatState) {
            case 0:
                DrawTextInColor(0x20, "ATTACKING", g_smallFont, g_drawSurface, row * 54 + 3, 0x16, NULL, 0);
                break;
            case 1:
                DrawTextInColor(0x20, "BOARDING", g_smallFont, g_drawSurface, row * 54 + 3, 0x16, NULL, 0);
                break;
            case 2:
                DrawTextInColor(0x20, "EVADING", g_smallFont, g_drawSurface, row * 54 + 3, 0x16, NULL, 0);
                break;
            case 3:
                DrawTextInColor(0x20, "SUNK", g_smallFont, g_drawSurface, row * 54 + 3, 0x16, NULL, 0);
                break;
            }
            if (g_ships[i].gold > 0) {
                goldBar = g_ships[i].gold * 37.0 / 2400.0;
                FillSurfaceRect(g_drawSurface, row * 0x35 + 0x32, 0x3a - (int)goldBar, row * 0x35 + 0x33, 0x3a, 0x40, NULL);
            }
            if (g_ships[i].combatState == 1) {
                FillSurfaceRect(g_drawSurface, row * 0x35 + 6, 0x1d, row * 0x35 + 0x2d, 0x1f, 8, NULL);
                crewTotal = (g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount +
                    g_player.boardingSailorCount + g_player.apprenticeCount + g_player.boardingApprenticeCount;
                crewBar = crewTotal * (40.0 / (crewTotal + ((g_ships[i].soldierCount + g_ships[i].armedSoldierCount) * 2 +
                    g_ships[i].sailorCount + g_ships[i].armedSailorCount + g_ships[i].apprenticeCount +
                    g_ships[i].armedApprenticeCount)));
                FillSurfaceRect(g_drawSurface, row * 0x35 + 6, 0x1d, (int)crewBar + 6 + row * 0x35, 0x1f, 1, NULL);
            }
            DrawAutocombatShipDamage(i, row, 0);
            SettleShipGold(i);
        }
    }
    DrawPlayerShipStatus();
    UpdateGoldAndCrewStatus(2);
    CopySurfaceRect(g_panelImageUnk, 0x12e, 0x36, 4, 0x48, g_drawSurface, 0x106, 0x80);
    FillSurfaceRect(g_drawSurface, 0x107, 0xc6 - g_goldBarHeight, 0x108, 0xc6, 0x30, NULL);
    CopySurfaceRect(g_panelImageUnk, 0x10, 0xbe, 0x41, 9, g_drawSurface, 0x10, 0xbe);
    sprintf(text, "%d", g_player.soldierCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x11, 0xc0, NULL, 0);
    sprintf(text, "%d", g_player.sailorCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x2b, 0xc0, NULL, 0);
    sprintf(text, "%d", g_player.apprenticeCount);
    DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x45, 0xc0, NULL, 0);
    if (g_player.roundAmmo < 1)
        g_player.roundAmmo = 0;
    if (g_player.chainAmmo < 1)
        g_player.chainAmmo = 0;
    if (g_player.grapeAmmo < 1)
        g_player.grapeAmmo = 0;
    CopySurfaceRect(g_panelImageUnk, 0x27, 0x80, 0x34, 9, g_drawSurface, 0x27, 0x80);
    if (g_player.ammoType == 0)
        ammo = g_player.roundAmmo;
    else if (g_player.ammoType == 1)
        ammo = g_player.chainAmmo;
    else if (g_player.ammoType == 2)
        ammo = g_player.grapeAmmo;
    else
        ammo = 0;
    if (ammo > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x4f, 0x82, NULL, 0);
    } else {
        sprintf(text, "%d", ammo);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x4f, 0x82, NULL, 0);
    }
    if (g_player.smallArms > 999) {
        DrawTextInColor(0x14, "+++", g_smallFont, g_drawSurface, 0x34, 0x82, NULL, 0);
    } else {
        sprintf(text, "%d", g_player.smallArms);
        DrawTextInColor(0x14, text, g_smallFont, g_drawSurface, 0x34, 0x82, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00054C51 */
char CanShipBoardPlayer(int shipSlot)
{
    int classLimit[6] = {75, 100, 150, 200, 190, 300};
    int count;
    int arms;
    int total;
    int moraleScale;
    int healthScale;

    g_ships[shipSlot].armedApprenticeCount = 0;
    g_ships[shipSlot].armedSailorCount = 0;
    g_ships[shipSlot].armedSoldierCount = 0;
    arms = g_ships[shipSlot].smallArms;
    for (count = 0; count < g_ships[shipSlot].soldierCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedSoldierCount++;
    }
    for (count = 0; count < g_ships[shipSlot].sailorCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedSailorCount++;
    }
    for (count = 0; count < g_ships[shipSlot].apprenticeCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedApprenticeCount++;
    }
    total = (g_ships[shipSlot].soldierCount + g_ships[shipSlot].armedSoldierCount) * 2 + g_ships[shipSlot].sailorCount +
        g_ships[shipSlot].armedSailorCount + g_ships[shipSlot].apprenticeCount + g_ships[shipSlot].armedApprenticeCount;
    moraleScale = (g_ships[shipSlot].morale + 0x96) / 200;
    healthScale = (g_ships[shipSlot].health + 0x96) / 200;
    moraleScale *= healthScale;
    total *= moraleScale;
    return total > classLimit[g_player.shipType];
}

/* FUNCTION: HST 0x00054DA7 */
char CanPlayerBoardShip(char shipSlot)
{
    int classLimit[6] = {75, 100, 150, 200, 190, 300};
    int count;
    int arms;
    int total;
    int moraleScale;
    int healthScale;

    g_ships[shipSlot].armedApprenticeCount = 0;
    g_ships[shipSlot].armedSailorCount = 0;
    g_ships[shipSlot].armedSoldierCount = 0;
    arms = g_ships[shipSlot].smallArms;
    for (count = 0; count < g_ships[shipSlot].soldierCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedSoldierCount++;
    }
    for (count = 0; count < g_ships[shipSlot].sailorCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedSailorCount++;
    }
    for (count = 0; count < g_ships[shipSlot].apprenticeCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_ships[shipSlot].armedApprenticeCount++;
    }
    g_player.boardingApprenticeCount = 0;
    g_player.boardingSailorCount = 0;
    g_player.boardingSoldierCount = 0;
    arms = g_player.smallArms;
    for (count = 0; count < g_player.soldierCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingSoldierCount++;
    }
    for (count = 0; count < g_player.sailorCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingSailorCount++;
    }
    for (count = 0; count < g_player.apprenticeCount; count++) {
        if (arms == 0)
            break;
        arms--;
        g_player.boardingApprenticeCount++;
    }
    total = (g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount +
        g_player.boardingSailorCount + g_player.apprenticeCount + g_player.boardingApprenticeCount;
    moraleScale = (g_player.morale + 0x226) / 600;
    healthScale = (g_player.crewHealth + 0x226) / 600;
    moraleScale *= healthScale;
    total *= moraleScale;
    return total > classLimit[g_ships[shipSlot].shipType];
}

/* FUNCTION: HST 0x00054F88 */
char ShipWinsSpeedRoll(char shipSlot)
{
    float playerRoll;
    float shipRoll;
    char playerDie;
    char shipDie;

    playerRoll = GetPlayerSailSpeed();
    shipRoll = GetShipSailSpeed(shipSlot);
    playerDie = RandomBelow(6);
    if (g_isSailingUnk != 0)
        playerRoll = (short)playerDie + playerRoll;
    else
        playerRoll = (short)playerDie;
    shipDie = RandomBelow(6);
    if (g_ships[shipSlot].isSailingUnk != 0)
        shipRoll = (short)shipDie + shipRoll;
    else
        shipRoll = (short)shipDie;
    return shipRoll > playerRoll;
}

/* FUNCTION: HST 0x0005504C */
void ShowNoCrewEnding(void)
{
    DrawPanel(0, 0, 0x14, 3, 1);
    DrawText("None of your crew are alive!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    ShowSurface(g_drawSurface);
    PlayDigiClip("pv14.raw", g_player.nation);
    WaitForDoneButton(0x88, 0x14);
    CloseSoundStream();
    QuitToDos();
}

/* FUNCTION: HST 0x000550C9 */
void ShowBankruptcyEnding(void)
{
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "lose.pal");
    LoadLbm("lose.lbm", g_drawSurface, 0);
    ShowSurface(g_drawSurface);
    DrawText("Without enough savings to fund a ship, both", g_textFont, g_drawSurface, 0xc, 0x84, NULL, 0);
    DrawText("your ship and your career sink without a trace.", g_textFont, g_drawSurface, 0xc, 0x8e, NULL, 0);
    DrawSmallPanel(0x88, 0xa2, 6, 2, 1);
    DrawTextInColor(0x24, "THE END", g_smallFont, g_drawSurface, 0x8e, 0xa8, NULL, 0);
    ShowSurface(g_drawSurface);
    PlayMusic("hs_lose.xmi");
    FadeInPalette(g_palette, 0);
    PlayDigiClip("pv44.raw", g_player.nation);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
    } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0 || g_mouseXInt <= 0x88 || g_mouseYInt <= 0xa2
             || g_mouseXInt >= 0xb8 || g_mouseYInt >= 0xb2);
    DrawSmallPanel(0x88, 0xa2, 6, 2, 2);
    DrawTextInColor(0x24, "THE END", g_smallFont, g_drawSurface, 0x8e, 0xa8, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0xa2, 6, 2, 1);
    DrawTextInColor(0x24, "THE END", g_smallFont, g_drawSurface, 0x8e, 0xa8, NULL, 0);
}
