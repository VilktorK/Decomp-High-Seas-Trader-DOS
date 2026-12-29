/* Part p37BB3 of the area game (unit u10B8B): the event message of the sea panel (DrawEventMessage), the
 * choice of the active event (SetActiveEvent), the date box (DrawSeaDate), the bank rate change of each
 * nation (UpdateBankRatesUnk), the sea minimap (DrawSeaMinimap), the heading indicator, the wind level
 * sprite and the view sprite. The original is the code at 0x37BB3 to 0x38D52.
 */
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00037BB3 */
void DrawEventMessage(void)
{
    switch (g_eventType) {
    case 0:
        break;
    case 1:
        break;
    case 2:
        DrawPanel(0x60, 10, 8, 2, 1);
        DrawText("We've hit rocks!", g_messageArea, g_drawSurface, 0x6a, 0x14, 0, 0);
        break;
    case 3:
        DrawPanel(0x58, 11, 9, 2, 1);
        DrawText("We've hit a sandbar!", g_messageArea, g_drawSurface, 0x62, 0x14, 0, 0);
        break;
    case 6:
        DrawPanel(0x28, 10, 15, 2, 1);
        DrawText("You haven't set any waypoints.", g_messageArea, g_drawSurface, 0x32, 0x10, 0, 0);
        break;
    case 7:
        DrawPanel(0, 0, 20, 2, 1);
        DrawText("Our present course will shipwreck us!", g_messageArea, g_drawSurface, 8, 8, 0, 0);
        break;
    case 8:
        DrawPanel(0x60, 10, 8, 2, 1);
        if (g_voyageViewIndex == 0)
            DrawText("Forward view", g_messageArea, g_drawSurface, 0x6a, 0x14, 0, 0);
        if (g_voyageViewIndex == 1)
            DrawText("Starboard view", g_messageArea, g_drawSurface, 0x6a, 0x14, 0, 0);
        if (g_voyageViewIndex == 2)
            DrawText("Aft view", g_messageArea, g_drawSurface, 0x6a, 0x14, 0, 0);
        if (g_voyageViewIndex == 3)
            DrawText("Port view", g_messageArea, g_drawSurface, 0x6a, 0x14, 0, 0);
        break;
    case 9:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, we can't get any closer!", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("We'll run aground!", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        break;
    case 10:
        DrawPanel(0x3c, 10, 0xc, 2, 1);
        DrawText("Captain, the water is getting", g_messageArea, g_drawSurface, 0x46, 0x10, 0, 0);
        DrawText("very shallow here.", g_messageArea, g_drawSurface, 0x46, 0x1a, 0, 0);
        break;
    case 11:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("north.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 12:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("south.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 13:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("east.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 14:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("west.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 15:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("northeast.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 16:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("southeast.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 17:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("southwest.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 18:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Looks like a storm's a brew'n", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("northwest.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 31:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("north.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 32:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("south.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 33:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("east.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 34:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("west.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 35:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("northeast.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 36:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("southeast.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 37:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("southwest.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    case 38:
        DrawPanel(0x14, 10, 0x10, 2, 1);
        DrawText("Captain, there's a storm sighted", g_messageArea, g_drawSurface, 0x1e, 0x10, 0, 0);
        DrawText("to the", g_messageArea, g_drawSurface, 0x1e, 0x1a, 0, 0);
        DrawText("northwest.", g_messageArea, g_drawSurface, 0x50, 0x1a, 0, 0);
        break;
    }
}

/* FUNCTION: HST 0x0003840D */
void SetActiveEvent(char eventType)
{
    if (g_eventLocked == 0) {
        g_eventTimerUnk = 15;
        if (eventType == 8) {
            g_eventLocked = 1;
            g_eventTimerUnk = 30;
        }
        g_eventType = eventType;
    }
}

/* FUNCTION: HST 0x0003846F */
void DrawSeaDate(void)
{
    char yearText[8];
    char monthText[16];

    if (g_inCombat == 0) {
        CopySurfaceRect(g_panelImageUnk, 0xe5, 0x48, 0x37, 0xd, g_drawSurface, 0x28, 0x7e);
        /* The month is 255 after a ship lost in December (UpdateTurn, then g_month-- in RunVoyage). No case sets monthText
         * then, and the date shows what the stack holds: "0" at sea, or the crew count's low byte in UpdateTurn. */
        HW_LEFT_TEXT(monthText, g_leftDateText);
        switch (g_month) {
        case 0:
            strcpy(monthText, "Jan");
            break;
        case 1:
            strcpy(monthText, "Feb");
            break;
        case 2:
            strcpy(monthText, "Mar");
            break;
        case 3:
            strcpy(monthText, "Apr");
            break;
        case 4:
            strcpy(monthText, "May");
            break;
        case 5:
            strcpy(monthText, "Jun");
            break;
        case 6:
            strcpy(monthText, "Jul");
            break;
        case 7:
            strcpy(monthText, "Aug");
            break;
        case 8:
            strcpy(monthText, "Sep");
            break;
        case 9:
            strcpy(monthText, "Oct");
            break;
        case 10:
            strcpy(monthText, "Nov");
            break;
        case 11:
            strcpy(monthText, "Dec");
            break;
        }
        itoa(g_gameYear, yearText, 10);
        strcat(monthText, yearText);
        DrawText(monthText, g_textFont, g_drawSurface, 0x29, 0x7f, 0, 0);
    }
}

/* FUNCTION: HST 0x00038566 */
void UpdateBankRatesUnk(void)
{
    int i;
    float factor;

    for (i = 0; i < 6; i++) {
        factor = g_bankAccounts[i].bankRate * 0.01;
        HW_SUBTRACT_FLOAT(g_bankAccounts[i].bankBalance, HW_EXACT(g_bankAccounts[i].bankBalance) * factor);
        /* The original truncates the new balance in ST0 (__chp) before the bank store, and the ledger term reads that
         * truncated value, not the untruncated difference. */
        HW_ADD_FLOAT(g_ledgers[0].expense6Unk, HW_EXACT(g_bankAccounts[i].bankBalance) * factor);
    }
    for (i = 0; i < 6; i++) {
        unsigned int roll;
        roll = RandomBelow(10);
        switch (roll) {
        case 0:
            g_bankAccounts[i].bankRate -= 2;
            break;
        case 1:
        case 2:
            g_bankAccounts[i].bankRate--;
            break;
        case 7:
        case 8:
            g_bankAccounts[i].bankRate++;
            break;
        case 9:
            g_bankAccounts[i].bankRate += 2;
            break;
        }
        if (g_bankAccounts[i].bankRate < 3)
            g_bankAccounts[i].bankRate = 3;
        if (g_bankAccounts[i].bankRate > 12)
            g_bankAccounts[i].bankRate = 12;
    }
}

/* FUNCTION: HST 0x00038667 */
void DrawSeaMinimap(void)
{
    int cellX;
    int cellY;
    int cell;
    int shipColour;
    int playerCellX;
    int playerCellY;
    int pixelX;
    int pixelY;
    int i;

    playerCellX = g_playerX >> 6;
    playerCellY = g_playerY >> 6;
    pixelY = 140;
    FillSurfaceRect(g_drawSurface, 208, pixelY, 260, 187, 156, 0);
    if (g_inCombat == 0) {
        cellY = playerCellY - 12;
        for (; cellY < playerCellY + 12; cellY++) {
            pixelX = 208;
            for (cellX = playerCellX - 13; cellX < playerCellX + 13; cellX++) {
                if (cellX > -1 && cellX < 996 && cellY > -1 && cellY < 450) {
                    cell = HW_SEA_CELL(cellX, cellY);
                    if (cell < 20 && cell > 0) {
                        PlotPixel(g_drawSurface, pixelX, pixelY, 7, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, 7, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, 7, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, 7, 0);
                    }
                    if (stricmp(g_player.captainName, "Koomey") == 0 && cell > 19 && cell < 25) {
                        PlotPixel(g_drawSurface, pixelX, pixelY, 3, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, 3, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, 3, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, 3, 0);
                    }
                    if (cell > 99 && cell < 110) {
                        shipColour = 100;
                        for (i = 0; i < 3; i++) {
                            if (g_ships[i].worldRow >> 6 == cellX && g_ships[i].worldCol >> 6 == cellY
                                && g_ships[i].useAltSpeedUnk == 1)
                                shipColour = 1;
                        }
                        PlotPixel(g_drawSurface, pixelX, pixelY, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, shipColour, 0);
                    }
                    if (cell == 250) {
                        PlotPixel(g_drawSurface, pixelX, pixelY, 0x9a, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, 0x9a, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, 0x9a, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, 0x9a, 0);
                    }
                    if (cell == 254) {
                        PlotPixel(g_drawSurface, pixelX, pixelY, 0x98, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, 0x98, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, 0x98, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, 0x98, 0);
                    }
                    if (cell == 3 || cell == 7 || cell == 11 || cell == 15 || cell == 19) {
                        PlotPixel(g_drawSurface, pixelX, pixelY, 0xff, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, 0xff, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, 0xff, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, 0xff, 0);
                    }
                }
                pixelX += 2;
            }
            pixelY += 2;
        }
    } else {
        cellY = playerCellY - 12;
        for (; cellY < playerCellY + 12; cellY++) {
            pixelX = 208;
            for (cellX = playerCellX - 13; cellX < playerCellX + 13; cellX++) {
                if (cellX > -1 && cellX < 996 && cellY > -1 && cellY < 450) {
                    cell = HW_SEA_CELL(cellX, cellY);
                    if (cell > 99 && cell < 110) {
                        shipColour = 100;
                        for (i = 0; i < 3; i++) {
                            if (g_ships[i].worldRow >> 6 == cellX && g_ships[i].worldCol >> 6 == cellY
                                && g_ships[i].useAltSpeedUnk == 1)
                                shipColour = 1;
                        }
                        PlotPixel(g_drawSurface, pixelX, pixelY, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX, pixelY + 1, shipColour, 0);
                        PlotPixel(g_drawSurface, pixelX + 1, pixelY + 1, shipColour, 0);
                    }
                }
                pixelX += 2;
            }
            pixelY += 2;
        }
    }
    PlotPixel(g_drawSurface, 0xea, 0xa4, 0x62, 0);
    PlotPixel(g_drawSurface, 0xeb, 0xa4, 0x62, 0);
    PlotPixel(g_drawSurface, 0xea, 0xa5, 0x62, 0);
    PlotPixel(g_drawSurface, 0xeb, 0xa5, 0x62, 0);
}

/* FUNCTION: HST 0x00038C2A */
void DrawHeadingIndicatorUnk(int argUnk)
{
    int heading = g_playerHeading / 80;

    PutSprite(heading, g_headingSpritesUnk, g_drawSurface, 6, 0x88, 0);
    if (g_hasRoute != 0)
        DrawCourseWindIndicator();
}

/* FUNCTION: HST 0x00038C77 */
void DrawWindLevelSprite(void)
{
    if (g_isSailingUnk != 0)
        PutSprite((g_windLevelUnk >> 1) + 5, g_windSpritesUnk, g_drawSurface, 0x9a, 0x84, 0);
    else
        PutSprite(g_windLevelUnk, g_windSpritesUnk, g_drawSurface, 0x9a, 0x84, 0);
    if (g_inCombat != 0)
        DrawCannonStatus();
}

/* FUNCTION: HST 0x00038CE6 */
void StepViewSprite(char step)
{
    if (step != 2) {
        if (step != 0)
            g_spriteViewIndex++;
        else
            g_spriteViewIndex--;
        if (g_spriteViewIndex > 3)
            g_spriteViewIndex = 0;
        if (g_spriteViewIndex < 0)
            g_spriteViewIndex = 3;
    }
    PutSprite(g_spriteViewIndex, g_viewSprites, g_drawSurface, 0x5f, 0x82, 0);
}
