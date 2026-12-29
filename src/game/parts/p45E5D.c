/* Part p45E5D of the area game (unit u10B8B): the ammunition page of a port (DrawAmmunitionScreen and
 * RunAmmunitionScreen). The original is the code at 0x45E5D to 0x46D52, with the 20-byte jump table of the
 * repair quality switch (0x45E49) before it.
 *
 * The page shows the Round, Chain and Grape rows (count, COST and WT of one 50-unit lot), the < and > buttons
 * of each row, the CANNON/REPAIR and SUPPLIES tabs and DONE. RunAmmunitionScreen runs the page until DONE: a
 * click on < sells one lot of the row (gold up by the lot's cost, cargo down by a ton), a click on > buys one
 * lot when the hold and the gold allow it.
 */
#include <conio.h>
#include <dos.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00045E5D */
void DrawAmmunitionScreen(int portIndex, float gold, float cargoTons)
{
    float price;
    int number;
    char numBuf[8];
    char text[32];

    number = g_ports[portIndex].sizeLevelUnk + 1;
    price = number * 0.04 * g_priceScaleUnk + 0.6;
    DrawPanel(0xaa, 0x3b, 9, 7, 1);
    DrawText("Round", g_messageArea, g_drawSurface, 0xb6, 0x45, NULL, 0);
    DrawText("Chain", g_messageArea, g_drawSurface, 0xb6, 0x5f, NULL, 0);
    DrawText("Grape", g_messageArea, g_drawSurface, 0xb6, 0x79, NULL, 0);
    sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 15.0f), "WT:", g_roundAmmoTrade * 0.02, "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0xb6, 0x51, NULL, 0);
    sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 20.0f), "WT:", g_chainAmmoTrade * 0.02, "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0xb6, 0x6b, NULL, 0);
    sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 25.0f), "WT:", g_grapeAmmoTrade * 0.02, "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0xb6, 0x85, NULL, 0);
    itoa(g_roundAmmoTrade, text, 10);
    DrawText(text, g_smallFont, g_drawSurface, 0x115, 0x45, NULL, 0);
    itoa(g_chainAmmoTrade, text, 10);
    DrawText(text, g_smallFont, g_drawSurface, 0x115, 0x5f, NULL, 0);
    itoa(g_grapeAmmoTrade, text, 10);
    DrawText(text, g_smallFont, g_drawSurface, 0x115, 0x79, NULL, 0);
    DrawSmallPanel(0x10f, 0x4b, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x115, 0x51, NULL, 0);
    DrawSmallPanel(0x11f, 0x4b, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x125, 0x51, NULL, 0);
    DrawSmallPanel(0x10f, 0x65, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x115, 0x6b, NULL, 0);
    DrawSmallPanel(0x11f, 0x65, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x125, 0x6b, NULL, 0);
    DrawSmallPanel(0x10f, 0x7f, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x115, 0x85, NULL, 0);
    DrawSmallPanel(0x11f, 0x7f, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x125, 0x85, NULL, 0);
    DrawSmallPanel(0xd8, 0x92, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xde, 0x98, NULL, 0);
    DrawPanel(0, 0, 10, 4, 1);
    DrawSmallPanel(0, 0x3c, 8, 2, 3);
    DrawText("CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 0x42, NULL, 0);
    DrawSmallPanel(0x40, 0x3c, 8, 2, 3);
    DrawText("SUPPLIES", g_smallFont, g_drawSurface, 0x52, 0x42, NULL, 0);
    DrawSmallPanel(0x80, 0x3c, 4, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x89, 0x42, NULL, 0);
    sprintf(text, "%s ", "Repairs:");
    switch (g_ports[portIndex].repairQuality) {
    case 0:
        strcat(text, "poor");
        break;
    case 1:
        strcat(text, "average");
        break;
    case 2:
        strcat(text, "good");
        break;
    case 3:
        strcat(text, "very good");
        break;
    case 4:
        strcat(text, "excellent");
        break;
    }
    DrawText(text, g_messageArea, g_drawSurface, 8, 8, NULL, 0);
    DrawText("Gold:", g_messageArea, g_drawSurface, 0x1c, 0x1b, NULL, 0);
    DrawText("Tonnage:", g_messageArea, g_drawSurface, 0x5f, 0x1b, NULL, 0);
    number = gold;
    itoa(number, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x1c, 0x27, NULL, 0);
    number = cargoTons;
    itoa(number, text, 10);
    strcat(text, "/");
    itoa(g_player.cargoCapacity, numBuf, 10);
    strcat(text, numBuf);
    DrawText(text, g_messageArea, g_drawSurface, 0x5e, 0x27, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x000464D4 */
void RunAmmunitionScreen(int portIndex, float gold, float cargoTons)
{
    float price;

    g_roundAmmoTrade = g_player.roundAmmo;
    g_chainAmmoTrade = g_player.chainAmmo;
    g_grapeAmmoTrade = g_player.grapeAmmo;
    price = (g_ports[portIndex].sizeLevelUnk + 1) * 0.04 * g_priceScaleUnk + 0.6;
    DrawAmmunitionScreen(portIndex, gold, cargoTons);
    for (;;) {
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
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        if (g_mouseXInt > 0xd8 && g_mouseYInt > 0x92 && g_mouseXInt < 0x108 && g_mouseYInt < 0xa2) {
            DrawSmallPanel(0xd8, 0x92, 6, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0xde, 0x98, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            g_player.roundAmmo = g_roundAmmoTrade;
            g_player.chainAmmo = g_chainAmmoTrade;
            g_player.grapeAmmo = g_grapeAmmoTrade;
            if ((float)g_player.gold > gold)
                g_ledgers[0].expense2Unk += labs((float)g_player.gold - gold);
            else if ((float)g_player.gold < gold)
                g_ledgers[0].income11Unk += labs((float)g_player.gold - gold);
            g_player.gold = gold;
            g_player.cargoLoad = cargoTons;
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            if (g_player.ammoType == -1) {
                if (g_player.roundAmmo != 0)
                    g_player.ammoType = 0;
                else if (g_player.chainAmmo != 0)
                    g_player.ammoType = 1;
                else if (g_player.grapeAmmo != 0)
                    g_player.ammoType = 2;
            }
            return;
        }
        if (g_mouseXInt > 0x10f && g_mouseYInt > 0x4b && g_mouseXInt < 0x11f && g_mouseYInt < 0x5b) {
            DrawSmallPanel(0x10f, 0x4b, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x115, 0x51, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_roundAmmoTrade - 0x32 > -1) {
                g_roundAmmoTrade -= 0x32;
                gold += ceil(price * 15);
                cargoTons -= 1.0;
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
        if (g_mouseXInt > 0x11f && g_mouseYInt > 0x4b && g_mouseXInt < 0x12f && g_mouseYInt < 0x5b) {
            DrawSmallPanel(0x11f, 0x4b, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x125, 0x51, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (cargoTons + 1 <= g_player.cargoCapacity) {
                if (gold - ceil(price * 15) > 0) {
                    g_roundAmmoTrade += 0x32;
                    gold -= ceil(price * 15);
                    cargoTons += 1.0;
                }
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
        if (g_mouseXInt > 0x10f && g_mouseYInt > 0x65 && g_mouseXInt < 0x11f && g_mouseYInt < 0x75) {
            DrawSmallPanel(0x10f, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x115, 0x6b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_chainAmmoTrade - 0x32 > -1) {
                g_chainAmmoTrade -= 0x32;
                gold += ceil(price * 20);
                cargoTons -= 1.0;
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
        if (g_mouseXInt > 0x11f && g_mouseYInt > 0x65 && g_mouseXInt < 0x12f && g_mouseYInt < 0x75) {
            DrawSmallPanel(0x11f, 0x65, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x125, 0x6b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (cargoTons + 1 < g_player.cargoCapacity) {
                if (gold - ceil(price * 20) > 0) {
                    g_chainAmmoTrade += 0x32;
                    gold -= ceil(price * 20);
                    cargoTons += 1.0;
                }
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
        if (g_mouseXInt > 0x10f && g_mouseYInt > 0x7f && g_mouseXInt < 0x11f && g_mouseYInt < 0x8f) {
            DrawSmallPanel(0x10f, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x115, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_grapeAmmoTrade - 0x32 > -1) {
                g_grapeAmmoTrade -= 0x32;
                gold += ceil(price * 25);
                cargoTons -= 1.0;
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
        if (g_mouseXInt > 0x11f && g_mouseYInt > 0x7f && g_mouseXInt < 0x12f && g_mouseYInt < 0x8f) {
            DrawSmallPanel(0x11f, 0x7f, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x125, 0x85, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (cargoTons + 1 < g_player.cargoCapacity) {
                if (gold - ceil(price * 25) > 0) {
                    g_grapeAmmoTrade += 0x32;
                    gold -= ceil(price * 25);
                    cargoTons += 1.0;
                }
            }
            DrawAmmunitionScreen(portIndex, gold, cargoTons);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_BUTTON]);
        }
    }
}
