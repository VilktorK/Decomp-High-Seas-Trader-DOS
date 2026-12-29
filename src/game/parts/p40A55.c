/* Part p40A55 of the area game: the CANNON/REPAIR screen of a port and cannon battery, and the adding and
 * removing of one cannon in a battery. The original is the code at 0x40A55 to 0x41720 (unit u10B8B).
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x00040A55 */
void DrawCannonRepairScreen(int port, int battery, int gold, float cargoTons)
{
    float price;
    int value;
    char number[8];
    char text[52];

    value = g_ports[port].sizeLevelUnk + 1;
    price = value * 0.04 * g_priceScaleUnk + 0.6;
    DrawPanel(0, 0, 10, 4, 1);
    DrawPanel(0, 0x49, 10, 8, 1);
    DrawSmallPanel(0, 0x3c, 8, 2, 3);
    DrawText("CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 0x42, NULL, 0);
    DrawSmallPanel(0x40, 0x3c, 8, 2, 3);
    DrawText("SUPPLIES", g_smallFont, g_drawSurface, 0x52, 0x42, NULL, 0);
    DrawSmallPanel(0x80, 0x3a, 4, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x89, 0x40, NULL, 0);
    sprintf(text, "%s ", "Repairs:");
    switch (g_ports[port].repairQuality) {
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
    itoa(gold, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x1c, 0x27, NULL, 0);
    value = cargoTons;
    itoa(value, text, 10);
    strcat(text, "/");
    itoa(g_player.cargoCapacity, number, 10);
    strcat(text, number);
    DrawText(text, g_messageArea, g_drawSurface, 0x5e, 0x27, NULL, 0);
    DrawPanel(0, 0x38, 0x14, 9, 1);
    sprintf(text, "%s ", "Cannons in");
    if (battery < 4)
        strcat(text, "starboard");
    else
        strcat(text, "port");
    strcat(text, " ");
    strcat(text, "bank");
    strcat(text, " ");
    switch (battery) {
    case 0:
    case 4:
        strcat(text, "one:");
        break;
    case 1:
    case 5:
        strcat(text, "two:");
        break;
    case 2:
    case 6:
        strcat(text, "three:");
        break;
    case 3:
        strcat(text, "four:");
        break;
    case 7:
        strcat(text, "four:");
        break;
    }
    strcat(text, " ");
    itoa(g_playerBatteries[battery].gunCount, number, 10);
    strcat(text, number);
    strcat(text, "/");
    itoa(g_playerMaxCannonsPerBattery, number, 10);
    strcat(text, number);
    DrawText(text, g_messageArea, g_drawSurface, 0x2f, 0x4a, NULL, 0);
    DrawText("Swivel Gun", g_messageArea, g_drawSurface, 0x1a, 0x60, NULL, 0);
    DrawText("Saker", g_messageArea, g_drawSurface, 0x1a, 0x7a, NULL, 0);
    DrawText("Demi-Culverin", g_messageArea, g_drawSurface, 0x1a, 0x93, NULL, 0);
    DrawText("Culverin", g_messageArea, g_drawSurface, 0xaf, 0x60, NULL, 0);
    DrawText("Demi-Cannon", g_messageArea, g_drawSurface, 0xaf, 0x7a, NULL, 0);
    DrawText("Cannon", g_messageArea, g_drawSurface, 0xaf, 0x93, NULL, 0);
    sprintf(text, "%s%.2f  %s0.3 %s", "COST:", ceil(price * 50.0f), "WT:", "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0x1a, 0x6b, NULL, 0);
    sprintf(text, "%s%.2f  %s1.0 %s", "COST:", ceil(price * 130.0f), "WT:", "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0x1a, 0x85, NULL, 0);
    sprintf(text, "%s%.2f  %s1.2 %s", "COST:", ceil(price * 235.0f), "WT:", "TONS");
    DrawText(text, g_smallFont, g_drawSurface, 0x1a, 0x9f, NULL, 0);
    if (g_ports[port].sizeLevelUnk > 2) {
        sprintf(text, "%s%.2f  %s2.0 %s", "COST:", ceil(price * 435.0f), "WT:", "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0xaf, 0x6b, NULL, 0);
    }
    if (g_ports[port].sizeLevelUnk > 4) {
        sprintf(text, "%s%.2f  %s2.5 %s", "COST:", ceil(price * 580.0f), "WT:", "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0xaf, 0x85, NULL, 0);
    }
    if (g_ports[port].sizeLevelUnk > 6) {
        sprintf(text, "%s%.2f  %s3.0 %s", "COST:", ceil(price * 800.0f), "WT:", "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0xaf, 0x9f, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 0) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x79, 0x5f, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x79, 0x5f, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 1) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x79, 0x79, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x79, 0x79, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 2) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x79, 0x93, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x79, 0x93, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 3) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x10e, 0x5f, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x10e, 0x5f, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 4) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x10e, 0x79, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x10e, 0x79, NULL, 0);
    }
    if (g_playerBatteries[battery].cannonTypeUnk == 5) {
        itoa(g_playerBatteries[battery].gunCount, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x10e, 0x93, NULL, 0);
    } else {
        DrawText("0", g_smallFont, g_drawSurface, 0x10e, 0x93, NULL, 0);
    }
    DrawSmallPanel(0x73, 0x65, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x79, 0x6b, NULL, 0);
    DrawSmallPanel(0x83, 0x65, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x89, 0x6b, NULL, 0);
    DrawSmallPanel(0x73, 0x7f, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x79, 0x85, NULL, 0);
    DrawSmallPanel(0x83, 0x7f, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x89, 0x85, NULL, 0);
    DrawSmallPanel(0x73, 0x99, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x79, 0x9f, NULL, 0);
    DrawSmallPanel(0x83, 0x99, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x89, 0x9f, NULL, 0);
    DrawSmallPanel(0x108, 0x65, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x10e, 0x6b, NULL, 0);
    DrawSmallPanel(0x118, 0x65, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x11e, 0x6b, NULL, 0);
    DrawSmallPanel(0x108, 0x7f, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x10e, 0x85, NULL, 0);
    DrawSmallPanel(0x118, 0x7f, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x11e, 0x85, NULL, 0);
    DrawSmallPanel(0x108, 0x99, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x10e, 0x9f, NULL, 0);
    DrawSmallPanel(0x118, 0x99, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x11e, 0x9f, NULL, 0);
    DrawSmallPanel(0x86, 0xaf, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x8c, 0xb5, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x000416A8 */
void AddCannonToBattery(int battery)
{
    PlaySoundEffect(0x17);
    g_playerBatteries[battery].gunCount++;
    g_playerBatteries[battery].reloadTicksLeft = 0;
}

/* FUNCTION: HST 0x000416DA */
void RemoveCannonFromBattery(int battery)
{
    PlaySoundEffect(0x17);
    g_playerBatteries[battery].gunCount--;
    if (g_playerBatteries[battery].gunCount == 0) {
        g_playerBatteries[battery].cannonTypeUnk = -1;
        g_playerBatteries[battery].reloadTicksLeft = -1;
    }
}
