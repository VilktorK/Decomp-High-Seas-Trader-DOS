/* Part p4B02E of the area game: the dock menu of a port (RunDockMenu, 0x4BF55) and the ship screens it opens:
 * the commissioned ship's arrival (ReceiveCommissionedShip, 0x4B02E), the sale of the player's ship at the dock
 * (SellShipAtDock, 0x4B183), the dock menu drawing (DrawDockMenu, 0x4B5D6), the purchase confirmation of a ship
 * offer (ConfirmBuyShipOffer, 0x4B72D) and the commission offer when no ship is for sale (OfferCommissionShip,
 * 0x4BC31). The original is the code at 0x4B02E to 0x4C32A. Unit u3EB51.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x0004B02E */
void ReceiveCommissionedShip(int port)
{
    int i;

    if (port == g_commission.port && g_commission.monthsLeft == 0) {
        g_player.shipType = g_commission.shipType;
        g_shipOnOrder = 0;
        g_commission.shipType = 0xff;
        ResetPlayerShipState();
        ApplyShipTypeStats();
        for (i = 0; i < 12; i++) {
            g_player.upperHullDamage[i] = 0;
            g_player.lowerHullDamage[i] = 0;
            g_player.upperHullQualityUnk[i] = g_ports[port].repairQuality;
            g_player.lowerHullQualityUnk[i] = g_ports[port].repairQuality;
        }
        for (i = 0; i < 3; i++) {
            g_player.stormDamage[i] = 0;
            g_player.mastDamage[i] = 0;
            g_player.componentQualityUnk[i] = g_ports[port].repairQuality;
        }
        DrawPanel(0, 0, 20, 4, 1);
        DrawText("Your new ship is waiting for you. All you", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("need to do is outfit her, and you're ready", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("to sail.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        PlayDigiClip("e07.raw", -1);
        WaitForDoneButton(0x88, 0x28);
        CloseSoundStream();
        AskNewShipName();
    }
}

/* FUNCTION: HST 0x0004B183 */
void SellShipAtDock(int port)
{
    float factor;
    int baseValue;
    int value;
    char stranded;
    int hullTotal;
    int stormTotal;
    int found;
    int affordable;
    int eligible;
    int i;

    hullTotal = 0;
    stormTotal = 0;
    stranded = 1;
    for (i = 0; i < 12; i++)
        hullTotal += g_player.upperHullDamage[i];
    for (i = 0; i < 12; i++)
        hullTotal += g_player.lowerHullDamage[i];
    for (i = 0; i < 3; i++)
        stormTotal += g_player.stormDamage[i];
    if (g_player.shipType == 0)
        baseValue = 3000;
    else if (g_player.shipType == 1)
        baseValue = 6000;
    else if (g_player.shipType == 2)
        baseValue = 10000;
    else if (g_player.shipType == 3)
        baseValue = 12000;
    else if (g_player.shipType == 4)
        baseValue = 15000;
    else
        baseValue = 20000;
    hullTotal /= 24;
    hullTotal += stormTotal / 3;
    value = 100 - hullTotal / 2 / 2;
    factor = value * 0.01;
    value = baseValue * factor;
    found = -1;
    for (i = 0; i < g_shipOfferCount; i++) {
        eligible = 1;
        affordable = 0;
        if (g_shipOffers[i].shipType > 1 && g_player.rank == 0 || g_shipOffers[i].shipType > 3 && g_player.rank < 2)
            eligible = 0;
        if (g_player.gold + value >= g_shipOffers[i].price)
            affordable = 1;
        if (affordable && eligible) {
            found = g_shipOffers[i].shipType;
            break;
        }
    }
    if (found != -1 && eligible && affordable)
        stranded = 0;
    if (port == g_commission.port && g_commission.monthsLeft == 0)
        stranded = 0;
    if (stranded) {
        CopySurface(g_panelImageUnk, g_drawSurface);
        DrawDockMenu();
        DrawPanel(0, 0, 20, 5, 1);
        DrawText("Captain, if you sold your ship you would be", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("stranded here!", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        WaitForDoneButton(0x88, 0x1e);
    } else {
        DrawSellShipPrompt(port, value);
        PlayDigiClip("e04.raw", -1);
        for (;;) {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                if (g_mouseXInt > 0x29 && g_mouseYInt > 0x43 && g_mouseXInt < 0x58 && g_mouseYInt < 0x52) {
                    DrawSmallPanel(0x29, 0x43, 6, 2, 4);
                    DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x2f, 0x49, 0, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawSellShipPrompt(port, value);
                    ResetPlayerShipState();
                    AddSoldShipToOffers(port);
                    g_ledgers[0].income12Unk += value;
                    g_player.gold += value;
                    g_player.shipType = 0xff;
                    ReceiveCommissionedShip(port);
                    break;
                }
                if (g_mouseXInt > 0x59 && g_mouseYInt > 0x43 && g_mouseXInt < 0x88 && g_mouseYInt < 0x52) {
                    DrawSmallPanel(0x59, 0x43, 6, 2, 4);
                    DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0x5f, 0x49, 0, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawSellShipPrompt(port, value);
                    break;
                }
            }
        }
    }
    CopySurface(g_panelImageUnk, g_drawSurface);
    DrawDockMenu();
}

/* FUNCTION: HST 0x0004B5D6 */
void DrawDockMenu(void)
{
    DrawPanel(0xb2, 10, 8, 5, 1);
    DrawText("Which dock?", g_messageArea, g_drawSurface, 0xc2, 20, 0, 0);
    DrawSmallPanel(0xc0, 0x28, 6, 2, 3);
    DrawText("BUY SHIP", g_smallFont, g_drawSurface, 0xc9, 0x2e, 0, 0);
    DrawSmallPanel(0xc0, 0x39, 6, 2, 3);
    DrawText("OUTFIT", g_smallFont, g_drawSurface, 0xc8, 0x3f, 0, 0);
    DrawSmallPanel(0xf3, 0x28, 6, 2, 3);
    DrawText("SELL SHIP", g_smallFont, g_drawSurface, 0xfb, 0x2e, 0, 0);
    DrawSmallPanel(0xf3, 0x39, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xff, 0x3f, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0004B72D */
int ConfirmBuyShipOffer(int offerIndex, int port)
{
    char text[32];
    int rating;

    DrawPanel(0x1f, 0x70, 0x10, 5, 1);
    switch (g_shipOffers[offerIndex].shipType) {
    case 0:
        DrawText("Fluyt", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    case 1:
        DrawText("Corvette", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    case 2:
        DrawText("Merchant", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    case 3:
        DrawText("Frigate", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    case 4:
        DrawText("East Indiaman", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    case 5:
        DrawText("Fourth-Rate", g_messageArea, g_drawSurface, 0x28, 0x79, 0, 0);
        break;
    }
    strcpy(text, "Damage:");
    strcat(text, " ");
    rating = g_shipOffers[offerIndex].ratingUnk;
    if (rating < 11)
        strcat(text, "Negligible");
    else if (rating < 41)
        strcat(text, "Light");
    else if (rating < 71)
        strcat(text, "Moderate");
    else
        strcat(text, "Heavy");
    DrawText(text, g_messageArea, g_drawSurface, 0x9a, 0x79, 0, 0);
    sprintf(text, "%s %d", "COST:", g_shipOffers[offerIndex].price);
    DrawText(text, g_messageArea, g_drawSurface, 0x73, 0x88, 0, 0);
    sprintf(text, "%s %d", "Funds:", g_player.gold);
    DrawText(text, g_messageArea, g_drawSurface, 0x73, 0x92, 0, 0);
    DrawText("Are you sure?", g_messageArea, g_drawSurface, 0x64, 0x9c, 0, 0);
    DrawSmallPanel(0x70, 0xa9, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0xaf, 0, 0);
    DrawSmallPanel(0xa1, 0xa9, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa7, 0xaf, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x70 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xa0 && g_mouseYInt < 0xb9) {
                DrawSmallPanel(0x70, 0xa9, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x76, 0xaf, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x70, 0xa9, 6, 2, 3);
                DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0xaf, 0, 0);
                ShowSurface(g_drawSurface);
                if (g_shipOffers[offerIndex].shipType > 1 && g_player.rank == 0) {
                    RefuseShipSale(port);
                    return 0;
                }
                if (g_shipOffers[offerIndex].shipType > 3 && g_player.rank < 2) {
                    RefuseShipSale(port);
                    return 0;
                }
                return 1;
            }
            if (g_mouseXInt > 0xa1 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xd1 && g_mouseYInt < 0xb9) {
                DrawSmallPanel(0xa1, 0xa9, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa7, 0xaf, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0xa1, 0xa9, 6, 2, 3);
                DrawText("NO", g_smallFont, g_drawSurface, 0xa7, 0xaf, 0, 0);
                ShowSurface(g_drawSurface);
                return 0;
            }
        }
    }
}

/* FUNCTION: HST 0x0004BC31 */
void OfferCommissionShip(int port)
{
    CloseAnimStream();
    LoadPortScene(port);
    CopySurface(g_panelImageUnk, g_drawSurface);
    DrawPanel(0, 0, 20, 4, 1);
    DrawText("Sorry captain, no ships available.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawSmallPanel(0x50, 0x1e, 10, 2, 3);
    DrawText("COMMISSION SHIP", g_smallFont, g_drawSurface, 0x56, 0x24, 0, 0);
    DrawSmallPanel(0xa0, 0x1e, 10, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xa6, 0x24, 0, 0);
    ShowSurface(g_drawSurface);
    PlayDigiClip("e05.raw", -1);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (g_mouseXInt > 0x50 && g_mouseYInt > 0x1e && g_mouseXInt < 0xa0 && g_mouseYInt < 0x2e) {
                DrawSmallPanel(0x50, 0x1e, 10, 2, 4);
                DrawTextInColor(0x2c, "COMMISSION SHIP", g_smallFont, g_drawSurface, 0x56, 0x24, 0, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                delay(50);
                DrawSmallPanel(0x50, 0x1e, 10, 2, 3);
                DrawText("COMMISSION SHIP", g_smallFont, g_drawSurface, 0x56, 0x24, 0, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                RunShipyard(port);
                return;
            }
            if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x1e && g_mouseXInt < 0xf0 && g_mouseYInt < 0x2e) {
                DrawSmallPanel(0xa0, 0x1e, 10, 2, 4);
                DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0xa6, 0x24, 0, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                delay(50);
                DrawSmallPanel(0xa0, 0x1e, 10, 2, 3);
                DrawText("DONE", g_smallFont, g_drawSurface, 0xa6, 0x24, 0, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                return;
            }
        }
    }
}

/* FUNCTION: HST 0x0004BF55 */
void RunDockMenu(int port)
{
    DrawDockMenu();
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (g_mouseXInt > 0xc0 && g_mouseYInt > 0x28 && g_mouseXInt < 0xf0 && g_mouseYInt < 0x38) {
                DrawSmallPanel(0xc0, 0x28, 6, 2, 4);
                DrawTextInColor(0x2c, "BUY SHIP", g_smallFont, g_drawSurface, 0xc9, 0x2e, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_shipOfferCount > 0) {
                    DrawDockMenu();
                    RunBuyShipScreen(port);
                } else {
                    OfferCommissionShip(port);
                }
                DrawDockMenu();
            }
            if (g_mouseXInt > 0xc0 && g_mouseYInt > 0x39 && g_mouseXInt < 0xf0 && g_mouseYInt < 0x49) {
                DrawSmallPanel(0xc0, 0x39, 6, 2, 4);
                DrawTextInColor(0x2c, "OUTFIT", g_smallFont, g_drawSurface, 0xc8, 0x3f, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawDockMenu();
                if (g_player.shipType != -1) {
                    PlayMusic("out_rep2.xmi");
                    RunSuppliesScreen(port, 0);
                    UpdateRateTotalsUnk();
                } else {
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("You do not have a ship to outfit.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    WaitForDoneButton(0x88, 0x14);
                }
                DrawDockMenu();
            }
            if (g_mouseXInt > 0xf3 && g_mouseYInt > 0x28 && g_mouseXInt < 0x123 && g_mouseYInt < 0x38) {
                DrawSmallPanel(0xf3, 0x28, 6, 2, 4);
                DrawTextInColor(0x2c, "SELL SHIP", g_smallFont, g_drawSurface, 0xfb, 0x2e, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawDockMenu();
                if (g_player.shipType != -1) {
                    SellShipAtDock(port);
                } else {
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("You haven't a ship to sell.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    PlayDigiClip("e06.raw", -1);
                    WaitForDoneButton(0x88, 0x14);
                    CloseSoundStream();
                    CopySurface(g_sceneImage, g_drawSurface);
                }
                DrawDockMenu();
            }
            if (g_mouseXInt > 0xf3 && g_mouseYInt > 0x39 && g_mouseXInt < 0x123 && g_mouseYInt < 0x49)
                break;
        }
    }
    DrawSmallPanel(0xf3, 0x39, 6, 2, 4);
    DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0xff, 0x3f, 0, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawDockMenu();
}
