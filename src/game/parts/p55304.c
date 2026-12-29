/* Part p55304 of the area game: the captain's ending when the ship sinks (ShowCaptainSinkEnding), the sinking
 * animation (AnimateShipSinking), the replacement of a lost ship with a new start (ReplaceLostShip) and the boat
 * sunk message (ShowBoatSunkMessage). The original is the code at 0x55304 to 0x55EE8 (the four functions of the
 * part, in address order; the jump table of ReplaceLostShip sits before it at 0x555FB).
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00055304 */
void ShowCaptainSinkEnding(void)
{
    DrawPanel(0, 0, 20, 4, 1);
    DrawText("The captain always goes down with his ship...", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawSmallPanel(0x88, 0x1e, 6, 2, 3);
    DrawText("THE END", g_smallFont, g_drawSurface, 0x8e, 0x24, 0, 0);
    ShowSurface(g_drawSurface);
    PlayMusic("hs_lose.xmi");
    FadeInPalette(g_palette, 0);
    PlayDigiClip("pv44.raw", g_player.nation);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit() != 0)
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
    } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0 || g_mouseXInt <= 0x88 || g_mouseYInt <= 0x1e ||
             g_mouseXInt >= 0xb8 || g_mouseYInt >= 0x2e);
    DrawSmallPanel(0x88, 0x1e, 6, 2, 4);
    DrawTextInColor(0x2c, "THE END", g_smallFont, g_drawSurface, 0x8e, 0x24, 0, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0x1e, 6, 2, 3);
    DrawText("THE END", g_smallFont, g_drawSurface, 0x8e, 0x24, 0, 0);
}

/* FUNCTION: HST 0x000554DE */
void AnimateShipSinking(void)
{
    int i;

    free(g_panelImageUnk);
    free(g_telescopeImage);
    g_panelImageUnk = malloc(320 * 400);
    PlayMusic("hs_lose.xmi");
    LoadLbm("deep1.lbm", g_sceneImage, 0);
    CopyPictureRect(g_sceneImage, 0, 0, 0x140, 200, g_panelImageUnk, 0, 0);
    LoadLbm("deep2.lbm", g_sceneImage, 0);
    CopyPictureRect(g_sceneImage, 0, 0, 0x140, 200, g_panelImageUnk, 0, 200);
    CopySurfaceRect(g_drawSurface, 0, 0, 0x140, 0x7c, g_panelImageUnk, 0, 0);
    for (i = 0; i < 0x113; i++) {
        CopyPictureRect(g_panelImageUnk, 0, i, 0x140, 0x7d, g_drawSurface, 0, 0);
        ShowSurface(g_drawSurface);
        delay(30);
    }
    sleep(3);
    ShowCaptainSinkEnding();
}

/* FUNCTION: HST 0x00055613 */
void ReplaceLostShip(char lossKindUnk)
{
    char months;
    char port;
    int i;
    int j;
    int total;
    char text[80];
    char nation;

    nation = -1;
    if (g_bankAccounts[g_player.nation].bankBalance > 2999) {
        nation = g_player.nation;
    } else {
        for (i = 0; i < 6; i++) {
            if (g_bankAccounts[i].bankBalance > 2999) {
                nation = i;
                break;
            }
        }
    }
    if (nation == -1) {
        if (lossKindUnk == 0)
            AnimateShipSinking();
        else
            ShowBankruptcyEnding();
        FadeOutPalette(0);
        QuitToDos();
    }
    months = RandomBelow(11) + 2;
    switch (nation) {
    case 0:
        port = 0x3c;
        g_playerX = 0x8880;
        g_playerY = 0x2200;
        break;
    case 1:
        port = 0x17;
        g_playerX = 0x8040;
        g_playerY = 0x2200;
        break;
    case 2:
        port = 0x3d;
        g_playerX = 0x8140;
        g_playerY = 0x2a00;
        break;
    case 3:
        port = 0x19;
        g_playerX = 0x8240;
        g_playerY = 0x2980;
        break;
    case 4:
        port = 0x1b;
        g_playerX = 0x7c00;
        g_playerY = 0x2dc0;
        break;
    case 5:
        port = 0x16;
        g_playerX = 0x7ec0;
        g_playerY = 0x2040;
        break;
    }
    g_playerFineX = g_playerX << 8;
    g_playerFineY = g_playerY << 8;
    PlaceTavernPeople();
    g_bankAccounts[nation].bankBalance -= 3000;
    g_ledgers[0].expense3Unk += 3000;
    for (i = 0; i < 8; i++) {
        g_visibleObjects[i].index = -1;
        g_visibleObjects[i].kind = -1;
        g_visibleObjects[i].distance = -1;
    }
    g_inZoneUnk = 0;
    g_player.ammoType = 0;
    g_player.shipType = 0;
    for (i = 0; i < 6; i++)
        g_player.slotFlagsUnk[i] = 0;
    for (i = 0; i < 12; i++)
        g_player.upperHullDamage[i] = 0;
    for (i = 0; i < 12; i++)
        g_player.lowerHullDamage[i] = 0;
    for (i = 0; i < 8; i++)
        g_player.cannonOrdersUnk[i] = 0;
    for (i = 0; i < 3; i++)
        g_player.stormDamage[i] = 0;
    for (i = 0; i < 3; i++)
        g_player.mastDamage[i] = 0;
    g_player.passengerCount = 0;
    g_player.cargoLoad = 0.0f;
    g_player.cargoCapacity = 300;
    g_player.moveDelay = 0;
    g_player.sailSpeed = g_shipClasses[g_player.shipType].sailSpeedUnk;
    g_player.sailSpeedUnk = g_shipClasses[g_player.shipType].altSailSpeedUnk;
    g_player.moveCountdown = g_player.sailSpeed;
    g_player.monthsSinceResetUnk = 0.0f;
    g_player.cargo[0] = 0;
    g_player.cargo[1] = 0;
    g_player.cargo[2] = 0;
    g_player.cargo[3] = 0;
    g_player.cargo[4] = 0;
    g_player.cargo[5] = 0;
    g_player.cargo[6] = 0;
    g_player.cargo[7] = 0;
    g_player.cargo[8] = 0;
    g_player.cargo[9] = 0;
    g_player.cargo[10] = 0;
    g_player.cargo[11] = 0;
    g_player.cargo[12] = 0;
    g_player.cargo[13] = 0;
    g_player.cargo[14] = 0;
    g_player.sailorCount = 50;
    g_ledgers[0].expense8Unk += g_player.gold;
    g_player.gold = 0;
    g_player.soldierCount = 0;
    g_player.apprenticeCount = 0;
    g_player.water = 200;
    g_player.meat = 200;
    g_player.fruitStock = 200;
    g_player.waterRation = 2;
    g_player.meatRation = 2;
    g_player.rumRation = 2;
    g_player.fruitRation = 2;
    g_player.waterRationSetting = 2;
    g_player.meatRationSetting = 2;
    g_player.rumRationSetting = 2;
    g_player.fruitRationSetting = 2;
    g_player.wagesOwed = 0;
    g_player.taxRate = 0.05f;
    g_player.taxOwed = 0;
    g_player.rum = 200;
    g_player.roundAmmo = 100;
    g_player.chainAmmo = 100;
    g_player.grapeAmmo = 100;
    g_player.sailcloth = 20;
    g_player.planks = 20;
    /* The original loads 100 into two registers and stores 100 ^ 100 = 0 (0x559AA, xor bl, al). */
    g_player.ammoType = 0;
    g_player.holdWater = 0;
    g_player.crewHealth = 50;
    g_player.morale = 50;
    g_player.smallArms = 50;
    g_player.helmsmanSkill = 9;
    g_player.hasHelmsman = 0;
    g_player.apprenticeWageRate = 3;
    g_player.soldierWageRate = 7;
    g_player.sailorWageRate = 5;
    g_player.helmsmanWage = 0;
    UpdateRateTotalsUnk();
    g_playerMaxCannonsPerBattery = g_shipClasses[g_player.shipType].maxCannonsPerBattery;
    for (i = 0; i < 8; i++) {
        g_playerBatteries[i].cannonTypeUnk = 1;
        g_playerBatteries[i].reloadTicksLeft = 0;
        g_playerBatteries[i].manned = 1;
        g_playerBatteries[i].gunCount = 1;
    }
    g_player.valueB8CF7Unk = g_player.sailorCount * 2 + g_player.apprenticeCount + (g_player.soldierCount + 2);
    for (i = 0; i < 11; i++) {
        g_player.routePoints[i + 1].mapX = -1;
        g_player.routePoints[i + 1].mapY = -1;
    }
    for (i = 0; i < 12; i++) {
        g_player.upperHullQualityUnk[i] = 0;
        g_player.lowerHullQualityUnk[i] = 0;
    }
    for (i = 0; i < 3; i++)
        g_player.componentQualityUnk[i] = 0;
    g_player.ratingUnk = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++)
            g_relationTableUnk[j][i] = 2;
    }
    g_player.lastCellX = g_playerX >> 6;
    g_player.lastCellY = g_playerY >> 6;
    total = CalcTotalTons();
    g_player.cargoLoad = total;
    DrawShipPanel();
    LoadShipClassImageUnk();
    g_activeShipCount = 0;
    for (i = 0; i < 3; i++) {
        g_ships[i].shipType = 0xff;
        g_ships[i].useAltSpeedUnk = 0;
    }
    g_inCombat = 0;
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "lose.pal");
    LoadLbm("lose.lbm", g_drawSurface, 0);
    ShowSurface(g_drawSurface);
    DrawText("Without a ship, you travel as a passenger. After", g_textFont, g_drawSurface, 0xc, 0x84, 0, 0);
    sprintf(text, "%d %s %s %s", months, "months you make your way to",
            g_ports[port].name, ",");
    DrawText(text, g_textFont, g_drawSurface, 0xa, 0x8e, 0, 0);
    DrawText("where you are able to invest your savings in a", g_textFont, g_drawSurface, 0xc, 0x98, 0, 0);
    DrawText("new ship.", g_textFont, g_drawSurface, 0xc, 0xa2, 0, 0);
    DrawSmallPanel(0x88, 0xac, 6, 2, 1);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xb2, 0, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit() != 0)
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
    } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0 || g_mouseXInt <= 0x88 || g_mouseYInt <= 0xac ||
             g_mouseXInt >= 0xb8 || g_mouseYInt >= 0xbc);
    DrawSmallPanel(0x88, 0xac, 6, 2, 2);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xb2, 0, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0xac, 6, 2, 1);
    DrawTextInColor(0x24, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xb2, 0, 0);
    ShowSurface(g_drawSurface);
    g_passengerTravel = 1;
    for (i = 0; i < months; i++)
        UpdateTurn();
    g_passengerTravel = 0;
    g_inPortUnk = port;
    g_goldBarHeight = 0;
}

/* FUNCTION: HST 0x00055E8E */
void ShowBoatSunkMessage(int shipIndex)
{
    DrawPanel(0, 0, 20, 3, 1);
    DrawText("Boat sunk!", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    ShowSurface(g_drawSurface);
    sleep(3);
}
