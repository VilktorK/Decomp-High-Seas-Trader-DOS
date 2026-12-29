/* Part p45239 of the area game: the SUPPLIES screen of a port (DrawSuppliesScreen). The original is the
 * code at 0x45239 to 0x45E44, with the jump table of the repair grades right before it at 0x45225.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x00045239 */
void DrawSuppliesScreen(int port, char showMaterials, float gold, float cargoTons)
{
    float price;
    int size;
    char number[8];
    char text[32];

    DrawPanel(0, 0, 10, 4, 1);
    DrawPanel(0, 0x49, 10, 8, 1);
    DrawSmallPanel(0, 0x3c, 8, 2, 3);
    DrawText("CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 0x42, 0, 0);
    DrawSmallPanel(0x40, 0x3c, 8, 2, 4);
    DrawText("SUPPLIES", g_smallFont, g_drawSurface, 0x52, 0x42, 0, 0);
    DrawSmallPanel(0x80, 0x3c, 4, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x89, 0x42, 0, 0);
    if (showMaterials == 0) {
        DrawSmallPanel(0xb9, 0xb3, 7, 2, 4);
        DrawText("RATIONS", g_smallFont, g_drawSurface, 0xc9, 0xb9, 0, 0);
        DrawSmallPanel(0xf1, 0xb3, 7, 2, 3);
    } else {
        DrawSmallPanel(0xb9, 0xb3, 7, 2, 3);
        DrawText("RATIONS", g_smallFont, g_drawSurface, 0xc9, 0xb9, 0, 0);
        DrawSmallPanel(0xf1, 0xb3, 7, 2, 4);
    }
    DrawText("MATERIALS", g_smallFont, g_drawSurface, 0xfb, 0xb9, 0, 0);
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
    DrawText(text, g_messageArea, g_drawSurface, 8, 8, 0, 0);
    DrawText("Gold:", g_messageArea, g_drawSurface, 0x1c, 0x1b, 0, 0);
    DrawText("Tonnage:", g_messageArea, g_drawSurface, 0x5f, 0x1b, 0, 0);
    DrawSmallPanel(0x79, 0x56, 2, 2, 3);
    DrawSmallPanel(0x89, 0x56, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x7f, 0x5c, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x8f, 0x5c, 0, 0);
    DrawSmallPanel(0x79, 0x75, 2, 2, 3);
    DrawSmallPanel(0x89, 0x75, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x7f, 0x7b, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x8f, 0x7b, 0, 0);
    DrawSmallPanel(0x79, 0x94, 2, 2, 3);
    DrawSmallPanel(0x89, 0x94, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x7f, 0x9a, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x8f, 0x9a, 0, 0);
    if (showMaterials == 0) {
        PutSprite(0, g_iconSprites, g_drawSurface, 8, 0x50, 0);
        PutSprite(1, g_iconSprites, g_drawSurface, 8, 0x70, 0);
        PutSprite(2, g_iconSprites, g_drawSurface, 8, 0x8e, 0);
        PutSprite(3, g_iconSprites, g_drawSurface, 8, 0xac, 0);
        DrawText("Water", g_messageArea, g_drawSurface, 0x20, 0x51, 0, 0);
        DrawText("Meat", g_messageArea, g_drawSurface, 0x20, 0x71, 0, 0);
        DrawText("Fruit", g_messageArea, g_drawSurface, 0x20, 0x8f, 0, 0);
        DrawText("Rum", g_messageArea, g_drawSurface, 0x20, 0xad, 0, 0);
        itoa(g_suppliesWater, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x50, 0, 0);
        itoa(g_suppliesMeat, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x6f, 0, 0);
        itoa(g_suppliesFruit, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x8e, 0, 0);
        itoa(g_suppliesRum, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0xaa, 0, 0);
        DrawSmallPanel(0x79, 0xb0, 2, 2, 3);
        DrawSmallPanel(0x89, 0xb0, 2, 2, 3);
        DrawText("<", g_smallFont, g_drawSurface, 0x7f, 0xb6, 0, 0);
        DrawText(">", g_smallFont, g_drawSurface, 0x8f, 0xb6, 0, 0);
    } else {
        PutSprite(4, g_iconSprites, g_drawSurface, 8, 0x50, 0);
        PutSprite(5, g_iconSprites, g_drawSurface, 8, 0x70, 0);
        PutSprite(6, g_iconSprites, g_drawSurface, 8, 0x8e, 0);
        PutSprite(7, g_iconSprites, g_drawSurface, 8, 0xac, 0);
        DrawText("Sailcloth", g_messageArea, g_drawSurface, 0x20, 0x51, 0, 0);
        DrawText("Planks", g_messageArea, g_drawSurface, 0x20, 0x71, 0, 0);
        DrawText("Small arms", g_messageArea, g_drawSurface, 0x20, 0x8f, 0, 0);
        DrawText("Ammunition", g_messageArea, g_drawSurface, 0x20, 0xad, 0, 0);
        itoa(g_suppliesSailcloth, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x50, 0, 0);
        itoa(g_suppliesPlanks, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x6f, 0, 0);
        itoa(g_suppliesSmallArms, number, 10);
        DrawText(number, g_smallFont, g_drawSurface, 0x7f, 0x8e, 0, 0);
        DrawSmallPanel(0x79, 0xb0, 4, 2, 3);
        DrawText("BUY", g_smallFont, g_drawSurface, 0x7f, 0xb6, 0, 0);
    }
    size = g_ports[port].sizeLevelUnk + 1;
    price = (size * 0.04 + 0.6) * g_priceScaleUnk;
    if (showMaterials == 0) {
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 10.0f), "WT:", g_suppliesWater * 0.002, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x5c, 0, 0);
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 30.0f), "WT:", g_suppliesMeat * 0.002, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x7c, 0, 0);
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 50.0f), "WT:", g_suppliesFruit * 0.002, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x9a, 0, 0);
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 100.0f), "WT:", g_suppliesRum * 0.002, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0xb8, 0, 0);
    } else {
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 20.0f), "WT:", g_suppliesSailcloth * 0.1, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x5c, 0, 0);
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 40.0f), "WT:", g_suppliesPlanks * 0.1, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x7c, 0, 0);
        sprintf(text, "%s%.2f  %s%.2f %s", "COST:", ceil(price * 15.0f), "WT:", g_suppliesSmallArms * 0.1, "TONS");
        DrawText(text, g_smallFont, g_drawSurface, 0x20, 0x9a, 0, 0);
    }
    size = gold;
    itoa(size, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x1c, 0x27, 0, 0);
    size = cargoTons;
    itoa(size, text, 10);
    strcat(text, "/");
    itoa(g_player.cargoCapacity, number, 10);
    strcat(text, number);
    DrawText(text, g_messageArea, g_drawSurface, 0x5e, 0x27, 0, 0);
    ShowSurface(g_drawSurface);
}
