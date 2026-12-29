/* Part p4A489 of the area game: the buy-ship screen of the shipyard, the sell-ship prompt, the reset of the
 * player's ship state, and the adding of a sold ship to the offers. The original is the code at 0x4A489 to
 * 0x4B02E (the four functions of build/evidence/p4A489/info.txt).
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x0004A489 */
void RunBuyShipScreen(int port)
{
    int offer;
    int i;
    int j;
    char remaining;

    DrawShipOfferList(port);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 60 && g_mouseYInt > 94 && g_mouseXInt < 155 && g_mouseYInt < 109 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(60, 94, 12, 2, 4);
            DrawTextInColor(0x2c, "COMMISSION SHIP", g_smallFont, g_drawSurface, 66, 100, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(60, 94, 12, 2, 3);
            DrawText("COMMISSION SHIP", g_smallFont, g_drawSurface, 66, 100, NULL, 0);
            RunShipyard(port);
            CloseAnimStream();
            LoadPortScene(port);
            DrawShipOfferList(port);
        } else if (g_mouseXInt > 158 && g_mouseYInt > 94 && g_mouseXInt < 253 && g_mouseYInt < 109 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(158, 94, 12, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 164, 100, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(158, 94, 12, 2, 3);
            DrawText("DONE", g_smallFont, g_drawSurface, 164, 100, NULL, 0);
            CloseAnimStream();
            LoadPortScene(port);
            DrawShipOfferList(port);
            break;
        } else if (g_mouseXInt > 45 && g_mouseYInt > 26 && g_mouseXInt < 61 && g_shipOfferCount * 16 +
            26 > g_mouseYInt && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            offer = (g_mouseYInt - 26) / 16;
            DrawSmallPanel(45, offer * 16 + 26, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(45, offer * 16 + 26, 2, 2, 3);
            ShowSurface(g_drawSurface);
            ViewShipOffer(offer);
            CloseAnimStream();
            LoadPortScene(port);
            DrawShipOfferList(port);
            FadeInPalette(g_palette, 0);
        } else if (g_mouseXInt > 15 && g_mouseYInt > 26 && g_mouseXInt < 31 && g_shipOfferCount * 16 +
            26 > g_mouseYInt && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            offer = (g_mouseYInt - 26) / 16;
            DrawSmallPanel(15, offer * 16 + 26, 2, 2, 4);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(15, offer * 16 + 26, 2, 2, 3);
            ShowSurface(g_drawSurface);
            if (g_player.gold < g_shipOffers[offer].price) {
                DrawPanel(0, 0, 20, 3, 1);
                DrawText("Sorry, you don't have enough money.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                PlayDigiClip("e03.raw", -1);
                WaitForDoneButton(133, 23);
                CloseSoundStream();
                DrawShipOfferList(port);
                continue;
            }
            if (ConfirmBuyShipOffer(offer, port) == 1 && SellCurrentShip() == 1) {
                g_player.shipType = g_shipOffers[offer].shipType;
                TakeOfferedShip(offer);
                g_ledgers[0].expense3Unk += g_shipOffers[offer].price;
                g_player.gold -= g_shipOffers[offer].price;
                for (i = offer; i < g_shipOfferCount; i++) {
                    g_shipOffers[i].shipType = g_shipOffers[i + 1].shipType;
                    for (j = 0; j < 12; j++) {
                        g_shipOffers[i].sectorHitUnk[j] = g_shipOffers[i + 1].sectorHitUnk[j];
                        g_shipOffers[i].sectorWearUnk[j] = g_shipOffers[i + 1].sectorWearUnk[j];
                    }
                    for (j = 0; j < 3; j++)
                        g_shipOffers[i].conditionUnk[j] = g_shipOffers[i + 1].conditionUnk[j];
                    g_shipOffers[i].price = g_shipOffers[i + 1].price;
                    g_shipOffers[i].ratingUnk = g_shipOffers[i + 1].ratingUnk;
                }
                AskNewShipName();
                remaining = --g_shipOfferCount;
                if (remaining < 0)
                    break;
                DrawShipOfferList(port);
            }
            CloseAnimStream();
            LoadPortScene(port);
            CopySurface(g_sceneImage, g_drawSurface);
            DrawShipOfferList(port);
        } else {
            g_buttonHeld = 1;
        }
    }
    CloseAnimStream();
    LoadPortScene(port);
    DrawDockMenu();
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0004AAA9 */
void DrawSellShipPrompt(int port, int shipValue)
{
    char text[20];

    DrawPanel(2, 10, 11, 5, 1);
    switch (g_player.shipType) {
    case 0:
        DrawText("Fluyt", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    case 1:
        DrawText("Corvette", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    case 2:
        DrawText("Merchant", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    case 3:
        DrawText("Frigate", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    case 4:
        DrawText("East Indiaman", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    case 5:
        DrawText("Fourth-Rate", g_messageArea, g_drawSurface, 12, 19, NULL, 0);
        break;
    }
    sprintf(text, "%s %d", "Ship Value:", shipValue);
    DrawText(text, g_messageArea, g_drawSurface, 23, 39, NULL, 0);
    DrawText("Do You want to sell?", g_messageArea, g_drawSurface, 22, 52, NULL, 0);
    DrawSmallPanel(41, 67, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 47, 73, NULL, 0);
    DrawSmallPanel(89, 67, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 95, 73, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0004AC73 */
int ResetPlayerShipState(void)
{
    int i;
    int total;

    g_player.passengerCount = 0;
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
    g_player.water = 0;
    g_player.meat = 0;
    g_player.fruitStock = 0;
    g_player.rum = 0;
    g_player.sailcloth = 0;
    g_player.planks = 0;
    g_player.roundAmmo = 0;
    g_player.chainAmmo = 0;
    g_player.grapeAmmo = 0;
    for (i = 0; i < 8; i++) {
        g_playerBatteries[i].cannonTypeUnk = -1;
        g_playerBatteries[i].gunCount = 0;
    }
    total = CalcTotalTons();
    g_player.cargoLoad = total;
    return total;
}

/* FUNCTION: HST 0x0004AD5B */
int AddSoldShipToOffers(int port)
{
    int slot;
    int hullSum;
    int condSum;
    int i;
    int j;
    int hullTerm;
    HwFloat factor;
    float sizeFactor;

    slot = 10;
    hullSum = 0;
    condSum = 0;
    if (g_shipOfferCount == 4) {
        for (i = 0; i < 4; i++) {
            if (g_ships[i].shipType < slot)
                slot = g_ships[i].shipType;
        }
    } else {
        slot = g_shipOfferCount;
    }
    if (g_shipOfferCount == 0)
        g_shipOfferCount = 1;
    g_shipOffers[slot].shipType = g_player.shipType;
    for (i = 0; i < 12; i++) {
        g_shipOffers[slot].sectorHitUnk[i] = g_player.upperHullDamage[i];
        g_shipOffers[slot].sectorWearUnk[i] = g_player.lowerHullDamage[i];
        g_shipOffers[slot].sectorHitTypeUnk[i] = g_player.upperHullQualityUnk[i];
        g_shipOffers[slot].sectorWearTypeUnk[i] = g_player.lowerHullQualityUnk[i];
    }
    for (i = 0; i < 3; i++) {
        g_shipOffers[slot].conditionUnk[i] = g_player.stormDamage[i];
        g_shipOffers[slot].conditionUnk[i + 3] = g_player.mastDamage[i];
        g_shipOffers[slot].conditionTypeUnk[i] = g_player.componentQualityUnk[i];
    }
    for (i = 0; i < 8; i++)
        g_shipOffers[slot].unusedUnk[i] = -1;
    for (j = 0; j < 12; j++) {
        hullSum += g_shipOffers[slot].sectorHitUnk[j];
        hullSum += g_shipOffers[slot].sectorWearUnk[j];
    }
    for (j = 0; j < 3; j++) {
        condSum += g_shipOffers[slot].conditionUnk[j];
        condSum += g_shipOffers[slot].conditionUnk[j + 3];
    }
    if (g_shipOffers[slot].shipType == 0)
        g_shipOffers[slot].price = 3000;
    else if (g_shipOffers[slot].shipType == 1)
        g_shipOffers[slot].price = 6000;
    else if (g_shipOffers[slot].shipType == 2)
        g_shipOffers[slot].price = 10000;
    else if (g_shipOffers[slot].shipType == 3)
        g_shipOffers[slot].price = 12000;
    else if (g_shipOffers[slot].shipType == 4)
        g_shipOffers[slot].price = 15000;
    else
        g_shipOffers[slot].price = 20000;
    hullSum = hullSum / 24 + condSum / 6;
    hullSum = hullSum / 2;
    g_shipOffers[slot].ratingUnk = hullSum;
    hullTerm = 100 - hullSum / 2;
    sizeFactor = (10 - g_ports[port].sizeLevelUnk) * 0.05;
    factor = hullTerm * 0.01 + sizeFactor;
    HW_STORED(factor);
    g_shipOffers[slot].price = g_shipOffers[slot].price * factor;
    /* No return value is set: EAX still holds the price, and every caller ignores it. */
    factor = g_shipOffers[slot].price * g_priceScaleUnk;
    g_shipOffers[slot].price = factor;
}
