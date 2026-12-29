/* Part p49631 of the area game: the shipyard (RunShipyard), the purchase of a commissioned ship (ConfirmShipPurchase),
 * the sale of the player's ship (SellCurrentShip), the ship taken from an offer (TakeOfferedShip) and the ship's
 * stats for its type (ApplyShipTypeStats). The original is the code at 0x49631 to 0x4A3A4.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00049631 */
void ConfirmShipPurchase(int port, int shipType)
{
    int price;
    float factor;
    HwFloat quote;
    int months;
    char typeName[20];
    char message[80];
    int result;

    if (shipType > 1 && g_player.rank < 1) {
#ifdef __WATCOMC__
        /* The original passes no argument: port is still in EAX. */
        RefuseShipSale();
#else
        RefuseShipSale(port);
#endif
        return;
    }
    if (shipType > 3 && g_player.rank < 2) {
#ifdef __WATCOMC__
        RefuseShipSale();
#else
        RefuseShipSale(port);
#endif
        return;
    }
    factor = (10 - g_ports[port].sizeLevelUnk) * 0.05 + 1.0;
    months = 5 - g_ports[port].sizeLevelUnk / 2;
    switch (shipType) {
    case 0:
        quote = factor * 3300.000000000001;
        price = quote;
        strcpy(typeName, "Fluyt");
        break;
    case 1:
        quote = factor * 6600.000000000001;
        price = quote;
        months = months * 2;
        strcpy(typeName, "Corvette");
        break;
    case 2:
        quote = factor * 11000.0;
        price = quote;
        months = months * 2;
        strcpy(typeName, "Merchant");
        break;
    case 3:
        quote = factor * 13200.0;
        price = quote;
        months = months * 3;
        strcpy(typeName, "Frigate");
        break;
    case 4:
        quote = factor * 16500.0;
        price = quote;
        months = months * 3;
        strcpy(typeName, "East Indiaman");
        break;
    case 5:
        quote = factor * 22000.0;
        price = quote;
        months = months * 4;
        strcpy(typeName, "Fourth-Rate");
        break;
    }
    quote = price * g_priceScaleUnk;
    price = quote;
    CloseAnimStream();
    LoadPortScene(port);
    DrawCommissionConfirm(price, months, typeName);
    PlayDigiClip("e01.raw", -1);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        HW_IDLE();
        if (g_mouseLeftHeld != 0) {
            if (0x6a < g_mouseXInt && 0x78 < g_mouseYInt && g_mouseXInt < 0x99 && g_mouseYInt < 0x87) {
                DrawSmallPanel(0x6a, 0x78, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x70, 0x7e, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x6a, 0x78, 6, 2, 3);
                DrawText("YES", g_smallFont, g_drawSurface, 0x70, 0x7e, NULL, 0);
                ShowSurface(g_drawSurface);
                if (g_player.gold < price) {
                    CloseAnimStream();
                    LoadPortScene(port);
                    DrawPanel(0, 0, 0x14, 3, 3);
                    DrawText("Sorry, you haven't the funds.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                    PlayDigiClip("e02.raw", -1);
                    WaitForDoneButton(0x88, 0x14);
                    CloseSoundStream();
                } else {
                    g_ledgers[0].expense3Unk = g_ledgers[0].expense3Unk + price;
                    g_player.gold = g_player.gold - price;
                    result = TryCommissionShip(shipType, months, port);
                    CloseAnimStream();
                    LoadPortScene(port);
                    if (result == 0) {
                        DrawPanel(0, 0, 0x14, 3, 1);
                        sprintf(message, "%s %d %s", "Your ship will be completed in", months, "months.");
                        DrawText(message, g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                        WaitForDoneButton(0x88, 0x14);
                    }
                }
                break;
            }
            if (0x9c < g_mouseXInt && 0x78 < g_mouseYInt && g_mouseXInt < 0xcb && g_mouseYInt < 0x87) {
                DrawSmallPanel(0x9c, 0x78, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa2, 0x7e, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x9c, 0x78, 6, 2, 3);
                DrawText("NO", g_smallFont, g_drawSurface, 0xa2, 0x7e, NULL, 0);
                ShowSurface(g_drawSurface);
                break;
            }
        }
    }
    CopySurface(g_panelImageUnk, g_drawSurface);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00049B13 */
void RunShipyard(int port)
{
    int row;
    int y;

    DrawCommissionPriceList(port);
    do {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (10 < g_mouseXInt && 0x1a < g_mouseYInt && g_mouseXInt < 0x1a && g_mouseYInt < 0x7a && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            row = (g_mouseYInt - 0x1a) / 16;
            DrawSmallPanel(10, y = row * 16 + 0x1a, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(10, y, 2, 2, 3);
            ShowSurface(g_drawSurface);
            ConfirmShipPurchase(port, row);
            DrawCommissionPriceList(port);
        }
    } while (g_mouseXInt <= 0x88 || g_mouseYInt <= 0x78 || g_mouseXInt >= 0xb8 || g_mouseYInt >= 0x88 || g_buttonHeld != 0);
    g_buttonHeld = 1;
    DrawSmallPanel(0x88, 0x78, 6, 2, 4);
    DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0x8e, 0x7e, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0x78, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0x8e, 0x7e, NULL, 0);
}

/* FUNCTION: HST 0x00049D3D */
char SellCurrentShip(void)
{
    int price;
    int value;
    float factor;
    char typeName[20];
    char message[80];
    int hullSum;
    int stormSum;

    hullSum = 0;
    stormSum = 0;
    if (g_player.shipType == -1)
        return 1;
    /* With the limit on the left, each loop jumps to its test as in the original. */
    for (g_sellSumIndex = 0; 12 > g_sellSumIndex; g_sellSumIndex++)
        hullSum = hullSum + g_player.upperHullDamage[g_sellSumIndex];
    for (g_sellSumIndex = 0; 12 > g_sellSumIndex; g_sellSumIndex++)
        hullSum = hullSum + g_player.lowerHullDamage[g_sellSumIndex];
    for (g_sellSumIndex = 0; 3 > g_sellSumIndex; g_sellSumIndex++)
        stormSum = stormSum + g_player.stormDamage[g_sellSumIndex];
    if (g_player.shipType == 0)
        price = 3000;
    else if (g_player.shipType == 1)
        price = 6000;
    else if (g_player.shipType == 2)
        price = 10000;
    else if (g_player.shipType == 3)
        price = 12000;
    else if (g_player.shipType == 4)
        price = 15000;
    else
        price = 20000;
    hullSum = hullSum / 24;
    hullSum = hullSum + stormSum / 3;
    value = 100 - hullSum / 2 / 2;
    factor = value * 0.01;
    value = price * factor;
    switch (g_player.shipType) {
    case 0:
        strcpy(typeName, "Fluyt");
        break;
    case 1:
        strcpy(typeName, "Corvette");
        break;
    case 2:
        strcpy(typeName, "Merchant");
        break;
    case 3:
        strcpy(typeName, "Frigate");
        break;
    case 4:
        strcpy(typeName, "East Indiaman");
        break;
    case 5:
        strcpy(typeName, "Fourth-Rate");
        break;
    }
    sprintf(message, "%s %s %s %d?", "Sell current", typeName, "for", value);
    CopySurface(g_sceneImage, g_drawSurface);
    DrawPanel(0, 0, 0x14, 3, 1);
    DrawText(message, g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawSmallPanel(0x70, 0x14, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x1a, NULL, 0);
    DrawSmallPanel(0xa0, 0x14, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x1a, NULL, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        HW_IDLE();
        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (0x70 < g_mouseXInt && 0x14 < g_mouseYInt && g_mouseXInt < 0xa0 && g_mouseYInt < 0x24) {
                DrawSmallPanel(0x70, 0x14, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x76, 0x1a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x70, 0x14, 6, 2, 3);
                DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x1a, NULL, 0);
                ShowSurface(g_drawSurface);
                ResetPlayerShipState();
                g_ledgers[0].income12Unk = g_ledgers[0].income12Unk + value;
                g_player.gold = g_player.gold + value;
                g_player.shipType = -1;
                return 1;
            }
            if (0xa0 < g_mouseXInt && 0x14 < g_mouseYInt && g_mouseXInt < 0xd0 && g_mouseYInt < 0x24) {
                DrawSmallPanel(0xa0, 0x14, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa6, 0x1a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0xa0, 0x14, 6, 2, 3);
                DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x1a, NULL, 0);
                ShowSurface(g_drawSurface);
                return 0;
            }
        }
    }
}

/* FUNCTION: HST 0x0004A20E */
void TakeOfferedShip(int offerIndex)
{
    int i;
    int crewSum;

    ResetPlayerShipState();
    g_playerMaxCannonsPerBattery = g_shipClasses[g_player.shipType].maxCannonsPerBattery;
    g_player.cargoCapacity = g_shipClasses[g_player.shipType].capacityUnk;
    for (;;) {
        crewSum = g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount);
        if (g_shipClasses[g_player.shipType].crewCapacity >= crewSum)
            break;
        if (g_player.apprenticeCount != 0)
            g_player.apprenticeCount = g_player.apprenticeCount - 1;
        if (g_player.sailorCount != 0)
            g_player.sailorCount = g_player.sailorCount - 1;
        if (g_player.soldierCount != 0)
            g_player.soldierCount = g_player.soldierCount - 1;
    }
    for (i = 0; i < 12; i++) {
        g_player.upperHullDamage[i] = g_shipOffers[offerIndex].sectorHitUnk[i];
        g_player.lowerHullDamage[i] = g_shipOffers[offerIndex].sectorWearUnk[i];
        g_player.upperHullQualityUnk[i] = g_shipOffers[offerIndex].sectorHitTypeUnk[i];
        g_player.lowerHullQualityUnk[i] = g_shipOffers[offerIndex].sectorWearTypeUnk[i];
    }
    for (i = 0; i < 3; i++) {
        g_player.stormDamage[i] = g_shipOffers[offerIndex].conditionUnk[i];
        g_player.mastDamage[i] = g_shipOffers[offerIndex].conditionUnk[i + 3];
        g_player.componentQualityUnk[i] = g_shipOffers[offerIndex].conditionTypeUnk[i];
    }
    g_player.moveDelay = 0;
    g_player.sailSpeed = g_shipClasses[g_player.shipType].sailSpeedUnk;
    g_player.sailSpeedUnk = g_shipClasses[g_player.shipType].altSailSpeedUnk;
    g_player.moveCountdown = g_player.sailSpeed;
    g_player.holdWater = 0;
    CalcPlayerShipRatingUnk();
}

/* FUNCTION: HST 0x0004A3A5 */
void ApplyShipTypeStats(void)
{
    g_playerMaxCannonsPerBattery = g_shipClasses[g_player.shipType].maxCannonsPerBattery;
    g_player.cargoCapacity = g_shipClasses[g_player.shipType].capacityUnk;
    while (g_shipClasses[g_player.shipType].crewCapacity < g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount)) {
        if (g_player.apprenticeCount != 0)
            g_player.apprenticeCount = g_player.apprenticeCount - 1;
        if (g_player.sailorCount != 0)
            g_player.sailorCount = g_player.sailorCount - 1;
        if (g_player.soldierCount != 0)
            g_player.soldierCount = g_player.soldierCount - 1;
    }
    g_player.moveDelay = 0;
    g_player.sailSpeed = g_shipClasses[g_player.shipType].sailSpeedUnk;
    g_player.sailSpeedUnk = g_shipClasses[g_player.shipType].altSailSpeedUnk;
    g_player.moveCountdown = g_player.sailSpeed;
    g_player.holdWater = 0;
    CalcPlayerShipRatingUnk();
}
