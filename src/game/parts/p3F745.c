/* Part p3F745 of the area game: the outfit screen of a port (DrawOutfitScreen) and the helpers it uses: the
 * ship with its meters (DrawShipClassPanel), the section panel (DrawSectionInfo) and the click wait of the
 * outfit screen (WaitForOutfitClick). The original is the code at 0x3F745 to 0x40A1E, with the jump tables and
 * the tables of sprite places (id, x, y) that DrawShipClassPanel copies to its frame.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include "hst.h"

/* A sprite place of the ship drawing: the sprite's number in the list and its x and y on the surface. */
typedef struct SpotUnk {
    int spriteId;
    int x;
    int y;
} SpotUnk;

/* FUNCTION: HST 0x0003F745 */
void DrawShipClassPanel(int shipClass)
{
    char text[12];
    SpotUnk upperSpots[12] = {{0, 210, 4}, {1, 167, 10}, {2, 167, 56}, {2, 167, 95}, {2, 167, 134}, {3, 167, 171},
        {4, 213, 191}, {5, 266, 171}, {2, 309, 134}, {2, 309, 95}, {2, 309, 56}, {6, 267, 10}};
    SpotUnk lowerSpots[15] = {{0, 227, 34}, {1, 208, 37}, {2, 209, 56}, {2, 209, 92}, {2, 209, 128}, {3, 209, 157},
        {4, 232, 176}, {5, 249, 157}, {2, 267, 126}, {2, 267, 92}, {2, 267, 56}, {6, 251, 37}, {0, 0, 0},
        {0, 0, 0}, {0, 0, 0}};
    SpotUnk cannonSpots[8] = {{7, 273, 54}, {7, 273, 88}, {7, 273, 122}, {7, 273, 156}, {8, 172, 54}, {8, 172, 88},
        {8, 172, 122}, {8, 172, 156}};     /* never used */
    SpotUnk sailSpots[3] = {{9, 219, 51}, {9, 219, 86}, {9, 219, 121}};
    SpotUnk mastSpots[3] = {{7, 241, 72}, {7, 241, 107}, {7, 241, 142}};
    int i;

    i = 0;
    do {
        if (0 < g_outfit.upperHull[i]) {
            PickMeterSprites(g_outfit.upperHull[i], 1);
            PutSprite(upperSpots[i].spriteId, g_currentMeterSprite, g_drawSurface, upperSpots[i].x,
                upperSpots[i].y, NULL);
        }
        i++;
    } while (i < 12);
    i = 0;
    do {
        if (0 < g_outfit.lowerHull[i]) {
            PickMeterSprites(g_outfit.lowerHull[i], 0);
            PutSprite(lowerSpots[i].spriteId, g_currentMeterSprite, g_drawSurface, lowerSpots[i].x,
                lowerSpots[i].y, NULL);
        }
        i++;
    } while (i < 12);
    i = 0;
    do {
        if (0 < g_outfit.sails[i]) {
            PickMeterSprites(g_outfit.sails[i], 1);
            PutSprite(sailSpots[i].spriteId, g_currentMeterSprite, g_drawSurface, sailSpots[i].x, sailSpots[i].y, NULL);
        }
        i++;
    } while (i < 3);
    i = 0;
    do {
        if (0 < g_outfit.masts[i]) {
            PickMeterSprites(g_outfit.masts[i], 0);
            PutSprite(mastSpots[i].spriteId, g_currentMeterSprite, g_drawSurface, mastSpots[i].x, mastSpots[i].y, NULL);
        }
        i++;
    } while (i < 3);
    if (shipClass == -1) {
        sprintf(text, "%d/%d", g_playerBatteries[0].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x49, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[1].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x6c, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[2].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x8e, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[3].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0xb0, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[4].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x49, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[5].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x6c, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[6].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x8e, NULL, 0);
        sprintf(text, "%d/%d", g_playerBatteries[7].gunCount, g_playerMaxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0xb0, NULL, 0);
        switch (g_player.shipType) {
        case 0:
            DrawTextInColor(0x24, "FLUYT", g_smallFont, g_drawSurface, 0xe6, 0x12, NULL, 0);
            break;
        case 1:
            DrawTextInColor(0x24, "CORVETTE", g_smallFont, g_drawSurface, 0xe0, 0x12, NULL, 0);
            break;
        case 2:
            DrawTextInColor(0x24, "MERCHANT", g_smallFont, g_drawSurface, 0xd7, 0x12, NULL, 0);
            break;
        case 3:
            DrawTextInColor(0x24, "FRIGATE", g_smallFont, g_drawSurface, 0xe3, 0x12, NULL, 0);
            break;
        case 4:
            DrawTextInColor(0x24, "E. INDIAMAN", g_smallFont, g_drawSurface, 0xd7, 0x12, NULL, 0);
            break;
        case 5:
            DrawTextInColor(0x24, "FOURTH-RATE", g_smallFont, g_drawSurface, 0xdb, 0x12, NULL, 0);
            break;
        }
    } else if (shipClass > 0) {
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x49, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x6c, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0x8e, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0x118, 0xb0, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x49, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x6c, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0x8e, NULL, 0);
        sprintf(text, "0/%d", g_shipClasses[shipClass].maxCannonsPerBattery);
        DrawText(text, g_textFont, g_drawSurface, 0xb5, 0xb0, NULL, 0);
        switch (shipClass) {
        case 0:
            DrawTextInColor(0x24, "FLUYT", g_smallFont, g_drawSurface, 0xe6, 0x12, NULL, 0);
            break;
        case 1:
            DrawTextInColor(0x24, "CORVETTE", g_smallFont, g_drawSurface, 0xe0, 0x12, NULL, 0);
            break;
        case 2:
            DrawTextInColor(0x24, "MERCHANT", g_smallFont, g_drawSurface, 0xd7, 0x12, NULL, 0);
            break;
        case 3:
            DrawTextInColor(0x24, "FRIGATE", g_smallFont, g_drawSurface, 0xe3, 0x12, NULL, 0);
            break;
        case 4:
            DrawTextInColor(0x24, "E. INDIAMAN", g_smallFont, g_drawSurface, 0xd7, 0x12, NULL, 0);
            break;
        case 5:
            DrawTextInColor(0x24, "FOURTH-RATE", g_smallFont, g_drawSurface, 0xdb, 0x12, NULL, 0);
            break;
        }
    }
}

/* FUNCTION: HST 0x0003FE66 */
void DrawSectionInfo(void)
{
    char text[52];

    if (g_outfitItem == -1)
        g_outfitItem = 0;
    DrawPanel(0, 0, 10, 7, 1);
    sprintf(text, "Section: ");
    if (g_outfitItem < 13)
        strcat(text, "Upper hull");
    else if (g_outfitItem < 25)
        strcat(text, "Lower hull");
    else if (g_outfitItem < 33)
        strcat(text, "Cannon");
    else if (g_outfitItem < 36)
        strcat(text, "Sail");
    else if (g_outfitItem < 39)
        strcat(text, "Mast");
    DrawText("Select section for", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("detailed view.", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    DrawText(text, g_messageArea, g_drawSurface, 10, 40, NULL, 0);
    sprintf(text, "%s %d", "Damage:", g_sectionValueUnk);
    strcat(text, "%");
    DrawText(text, g_messageArea, g_drawSurface, 10, 50, NULL, 0);
    DrawSmallPanel(0x3a, 0x5a, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x40, 0x60, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00040021 */
void DrawOutfitScreen(int portIndex, int repairAmount)
{
    int price;
    int quality;
    int multiplier;
    float factor;
    char number[8];
    char text[52];
    int i;
    int sum;

    quality = -1;
    price = -1;
    CopySurface(g_sceneImage, g_drawSurface);
    DrawShipClassPanel(-1);
    DrawPanel(0, 0, 10, 4, 1);
    DrawPanel(0, 0x49, 10, 8, 1);
    DrawSmallPanel(0, 0x3c, 8, 2, 4);
    DrawText("CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 0x42, NULL, 0);
    DrawSmallPanel(0x40, 0x3c, 8, 2, 3);
    DrawText("SUPPLIES", g_smallFont, g_drawSurface, 0x52, 0x42, NULL, 0);
    DrawSmallPanel(0x80, 0x3c, 4, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x89, 0x42, NULL, 0);
    strcpy(text, "Repairs:");
    strcat(text, " ");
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
    itoa(g_player.gold, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x1c, 0x27, NULL, 0);
    itoa(g_player.cargoLoad, text, 10);
    strcat(text, "/");
    itoa(g_player.cargoCapacity, number, 10);
    strcat(text, number);
    DrawText(text, g_messageArea, g_drawSurface, 0x5e, 0x27, NULL, 0);
    if (g_outfitItem == -1) {
        DrawShipClassPanel(g_outfitItem);
        DrawText("Select a component to", g_messageArea, g_drawSurface, 10, 0x53, NULL, 0);
        DrawText("repair, or cannon bank", g_messageArea, g_drawSurface, 10, 0x5d, NULL, 0);
        DrawText("to outfit.", g_messageArea, g_drawSurface, 10, 0x67, NULL, 0);
        sum = 0;
        for (i = 0; i < 12; i++) {
            sum += g_player.upperHullDamage[i];
            sum += g_player.lowerHullDamage[i];
        }
        for (i = 0; i < 3; i++) {
            sum += g_player.stormDamage[i];
            sum += g_player.mastDamage[i];
        }
        if (sum > 0) {
            DrawSmallPanel(0x35, 0xb0, 8, 2, 3);
            DrawText("REPAIR ALL", g_smallFont, g_drawSurface, 0x3b, 0xb6, NULL, 0);
        }
        sum = 0;
        for (i = 0; i < 12; i++) {
            if (g_player.upperHullQualityUnk[i] < g_ports[portIndex].repairQuality)
                sum++;
            if (g_player.lowerHullQualityUnk[i] < g_ports[portIndex].repairQuality)
                sum++;
        }
        for (i = 0; i < 3; i++) {
            if (g_player.componentQualityUnk[i] < g_ports[portIndex].repairQuality)
                sum++;
        }
        if (sum > 0) {
            DrawSmallPanel(0x35, 0xa0, 8, 2, 3);
            DrawText("UPGRADE ALL", g_smallFont, g_drawSurface, 0x3b, 0xa6, NULL, 0);
        }
        ShowSurface(g_drawSurface);
    } else {
        if (g_outfitItem < 13) {
            strcpy(text, "Upper hull");
            multiplier = 2;
            quality = g_player.upperHullQualityUnk[g_outfitItem];
            price = g_player.upperHullDamage[g_outfitItem];
        } else if (g_outfitItem < 25) {
            strcpy(text, "Lower hull");
            multiplier = 2;
            quality = g_player.lowerHullQualityUnk[g_outfitItem - 12];
            price = g_player.lowerHullDamage[g_outfitItem - 12];
        } else if (g_outfitItem < 33) {
            strcpy(text, "Cannon");
            multiplier = 0;
        } else if (g_outfitItem < 36) {
            strcpy(text, "Sail");
            multiplier = 1;
        } else if (g_outfitItem < 39) {
            strcpy(text, "Mast");
            multiplier = 3;
            quality = g_player.componentQualityUnk[g_outfitItem - 36];
            price = g_player.mastDamage[g_outfitItem - 36];
        }
        DrawText(text, g_messageArea, g_drawSurface, 0x2d, 0x55, NULL, 0);
        factor = g_ports[portIndex].sizeLevelUnk * 0.02 + 1.0;
        factor = multiplier * factor;
        factor = repairAmount * factor;
        if (g_outfitItem <= 32 || g_outfitItem >= 36) {
            strcpy(text, "Quality:");
            strcat(text, " ");
            if (quality == -1)
                strcat(text, "--");
            else {
                switch (quality) {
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
            }
            DrawText(text, g_messageArea, g_drawSurface, 10, 0x63, NULL, 0);
        }
        strcpy(text, "Damage:");
        strcat(text, " ");
        itoa(g_sectionValueUnk, number, 10);
        strcat(text, number);
        strcat(text, "%");
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0x79, NULL, 0);
        strcpy(text, "Repairs:");
        strcat(text, " ");
        itoa(repairAmount, number, 10);
        strcat(text, number);
        strcat(text, "%");
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0x86, NULL, 0);
        sprintf(text, "%s%.0f", "Repair cost:", factor);
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0x94, NULL, 0);
        strcpy(text, "Upgrade cost:");
        strcat(text, " ");
        if (quality == -1 || quality >= g_ports[portIndex].repairQuality) {
            strcat(text, "--");
        } else {
            price = 100 - price;
            price *= g_ports[portIndex].repairQuality - quality;
            price *= 10 + g_ports[portIndex].sizeLevelUnk;
            price /= 100;
            itoa(price, number, 10);
            strcat(text, number);
            g_outfitPriceUnk = price;
        }
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0xa1, NULL, 0);
        DrawSmallPanel(0x69, 0x82, 2, 2, 3);
        DrawText("<", g_smallFont, g_drawSurface, 0x6f, 0x88, NULL, 0);
        DrawSmallPanel(0x7a, 0x82, 2, 2, 3);
        DrawText(">", g_smallFont, g_drawSurface, 0x80, 0x88, NULL, 0);
        DrawSmallPanel(8, 0xae, 6, 2, 3);
        DrawText("REPAIR", g_smallFont, g_drawSurface, 0xe, 0xb4, NULL, 0);
        DrawSmallPanel(0x38, 0xae, 6, 2, 3);
        DrawText("UPGRADE", g_smallFont, g_drawSurface, 0x3e, 0xb4, NULL, 0);
        DrawSmallPanel(0x68, 0xae, 6, 2, 3);
        DrawText("CANCEL", g_smallFont, g_drawSurface, 0x6e, 0xb4, NULL, 0);
        ShowSurface(g_drawSurface);
    }
}

/* FUNCTION: HST 0x000408F9 */
int WaitForOutfitClick(char selectCannonUnk)
{
    int pixel;

    while (1) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt < 160)
            return g_mouseYInt;
        pixel = GetPixel(g_panelImageUnk, g_mouseXInt, g_mouseYInt);
        if (pixel > 0 && pixel < 13) {
            g_outfitValueUnk = g_outfit.upperHull[pixel - 1];
            g_sectionValueUnk = g_outfitValueUnk;
            g_outfitItem = pixel;
            return g_outfitValueUnk;
        }
        if (pixel > 12 && pixel < 25) {
            g_outfitValueUnk = g_outfit.lowerHull[pixel - 13];
            g_sectionValueUnk = g_outfitValueUnk;
            g_outfitItem = pixel;
            return pixel;
        } else if (pixel > 24 && pixel < 33) {
            if (selectCannonUnk == 1) {
                g_outfitValueUnk = g_outfit.cannon[pixel - 25];
                g_sectionValueUnk = g_outfitValueUnk;
                g_outfitItem = pixel;
                return pixel;
            } else {
                g_outfitValueUnk = g_outfit.cannon[pixel - 25];
                g_sectionValueUnk = g_outfitValueUnk;
                g_outfitItem = -1;
                return g_outfitValueUnk;
            }
        } else if (pixel > 32 && pixel < 36) {
            g_outfitValueUnk = g_outfit.sails[pixel - 33];
            g_sectionValueUnk = g_outfitValueUnk;
            g_outfitItem = pixel;
            return pixel;
        } else if (pixel > 35 && pixel < 39) {
            g_outfitValueUnk = g_outfit.masts[pixel - 36];
            g_sectionValueUnk = g_outfitValueUnk;
            g_outfitItem = pixel;
            return pixel;
        }
    }
}
