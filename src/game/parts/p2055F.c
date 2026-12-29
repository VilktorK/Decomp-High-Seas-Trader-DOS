/* Part p2055F of the area game: the charthouse of a port (the charts on the sea map, the Helmsmen count,
 * the cost and funds, the buy prompt that marks the bought chart's ports and markers as known), and the
 * helmsman hire list (the candidates with their skill rating and wage, and the hire prompt). The original is
 * the code at 0x2055F to 0x217D9.
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0002055F */
void DrawCharthouseScreen(int port, int chartSlot)
{
    char text[32];
    int i;
    int x1;
    int y1;
    int y2;
    int x2;

    CopySurface(g_panelImageUnk, g_drawSurface);
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0) {
            x1 = g_charts[i].minX / 3.1125;
            y1 = g_charts[i].minY / 2.34375;
            x2 = g_charts[i].maxX / 3.1125;
            y2 = g_charts[i].maxY / 2.34375;
            DrawSurfaceRectOutline(g_drawSurface, x1, y1, x2, y2, 0x18, NULL);
        }
    }
    for (i = 0; i < 20; i++) {
        if (g_player.chartLevel[i] > 0) {
            x1 = g_charts[i].minX / 3.1125;
            y1 = g_charts[i].minY / 2.34375;
            itoa(g_player.chartAge[i] / 12, text, 10);
            DrawText(text, g_smallFont, g_drawSurface, x1 + 2, y1 + 2, NULL, 0);
        }
    }
    for (i = 0; i < g_chartCount; i++) {
        x1 = g_charts[g_ports[port].chartList[i]].minX / 3.1125;
        y1 = g_charts[g_ports[port].chartList[i]].minY / 2.34375;
        x2 = g_charts[g_ports[port].chartList[i]].maxX / 3.1125;
        y2 = g_charts[g_ports[port].chartList[i]].maxY / 2.34375;
        DrawSurfaceRectOutline(g_drawSurface, x1 + 1, y1 - 1, x2 + 1, y2 - 1, 0xfd, NULL);
    }
    if (g_chartCount > 0) {
        x1 = g_charts[g_ports[port].chartList[chartSlot]].minX / 3.1125;
        y1 = g_charts[g_ports[port].chartList[chartSlot]].minY / 2.34375;
        x2 = g_charts[g_ports[port].chartList[chartSlot]].maxX / 3.1125;
        y2 = g_charts[g_ports[port].chartList[chartSlot]].maxY / 2.34375;
        DrawSurfaceRectOutline(g_drawSurface, x1 + 1, y1 - 1, x2 + 1, y2 - 1, 0xfc, NULL);
    }
    sprintf(text, "%s %d", "Helmsmen:", g_helmsmanCount);
    DrawText(text, g_textFont, g_drawSurface, 9, 0xa7, NULL, 0);
    DrawSmallPanel(0x17, 0xb0, 4, 2, 1);
    DrawTextInColor(0x20, "Hire", g_smallFont, g_drawSurface, 0x1d, 0xb6, NULL, 0);
    if (g_chartCount > 0) {
        DrawTextInColor(0x20, g_charts[g_ports[port].chartList[chartSlot]].name, g_smallFont, g_drawSurface, 0x7a,
            0xa7, NULL, 0);
        sprintf(text, "%s %d/%d", "Chart", chartSlot + 1, g_chartCount);
        DrawText(text, g_textFont, g_drawSurface, 0x7a, 0xb2, NULL, 0);
        sprintf(text, "%s %d", "COST:", (g_ports[port].sizeLevelUnk + 1) * 10 + 100);
        DrawText(text, g_textFont, g_drawSurface, 0xda, 0x9c, NULL, 0);
    }
    sprintf(text, "%s %d", "Funds:", g_player.gold);
    DrawText(text, g_textFont, g_drawSurface, 0xd0, 0xa7, NULL, 0);
    DrawSmallPanel(0xc0, 0xb0, 4, 2, 1);
    DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0xc6, 0xb6, NULL, 0);
    DrawSmallPanel(0xe0, 0xb0, 4, 2, 1);
    DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xe6, 0xb6, NULL, 0);
    DrawSmallPanel(0x100, 0xb0, 4, 2, 1);
    DrawTextInColor(0x20, "BUY", g_smallFont, g_drawSurface, 0x106, 0xb6, NULL, 0);
    DrawSmallPanel(0x120, 0xb0, 4, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x126, 0xb6, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00020ACD */
void DrawAreYouSurePrompt(void)
{
    DrawPanel(0xc5, 0x5b, 7, 4, 1);
    DrawText("Are you sure?", g_messageArea, g_drawSurface, 0xd2, 0x65, NULL, 0);
    DrawSmallPanel(0xdc, 0x7e, 4, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0xe2, 0x84, NULL, 0);
    DrawSmallPanel(0xfe, 0x7e, 4, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0x104, 0x84, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00020BA2 */
char ConfirmBuyChart(int port, int chartSlot)
{
    int i;
    int cost;

    DrawAreYouSurePrompt();
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0xdc && g_mouseYInt > 0x7e && g_mouseXInt < 0xfc && g_mouseYInt < 0x8e) {
            DrawSmallPanel(0xdc, 0x7e, 4, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0xe2, 0x84, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawAreYouSurePrompt();
            cost = (g_ports[port].sizeLevelUnk + 1) * 10 + 100;
            if (cost > g_player.gold) {
                DrawPanel(0, 0, 20, 3, 1);
                DrawText("Sorry, you haven't the funds.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                WaitForDoneButton(0x88, 0x14);
            } else {
                g_ledgers[0].expense1Unk += cost;
                g_player.gold = g_player.gold - cost;
                g_player.chartLevel[g_ports[port].chartList[chartSlot]] = g_gameYear;
                g_player.chartAge[g_ports[port].chartList[chartSlot]] = 0;
                for (i = 0; i < 100; i++) {
                    if (g_chartMarkers[i].chartIndex != -1 && g_chartMarkers[i].mapX > g_charts[g_ports[port].chartList[chartSlot]].minX - 1 && g_chartMarkers[i].mapY > g_charts[g_ports[port].chartList[chartSlot]].minY - 1 && g_chartMarkers[i].mapX < g_charts[g_ports[port].chartList[chartSlot]].maxX + 1 && g_chartMarkers[i].mapY < g_charts[g_ports[port].chartList[chartSlot]].maxY + 1) {
                        g_chartMarkers[i].chartIndex = -1;
                        g_chartMarkers[i].mapX = -1;
                        g_chartMarkers[i].mapY = -1;
                    }
                }
                PlaceChartMarkers(g_ports[port].chartList[chartSlot]);
                for (g_mouseXInt = 0; g_mouseXInt < 62; g_mouseXInt++) {
                    if (g_portInfos[g_mouseXInt].mapX > g_charts[g_ports[port].chartList[chartSlot]].minX &&
                        g_portInfos[g_mouseXInt].mapY > g_charts[g_ports[port].chartList[chartSlot]].minY &&
                            g_portInfos[g_mouseXInt].mapX < g_charts[g_ports[port].chartList[chartSlot]].maxX &&
                                g_portInfos[g_mouseXInt].mapY < g_charts[g_ports[port].chartList[chartSlot]].maxY && g_ports[g_mouseXInt].revealLevelUnk <= g_player.chartLevel[g_ports[port].chartList[chartSlot]])
                        g_portInfos[g_mouseXInt].revealed = 1;
                }
                for (g_mouseXInt = 0; g_mouseXInt < 30; g_mouseXInt++) {
                    if (g_portRecordsUnk.reveals[g_mouseXInt].mapX > g_charts[g_ports[port].chartList[chartSlot]].minX &&
                        g_portRecordsUnk.reveals[g_mouseXInt].mapY > g_charts[g_ports[port].chartList[chartSlot]].minY &&
                            g_portRecordsUnk.reveals[g_mouseXInt].mapX < g_charts[g_ports[port].chartList[chartSlot]].maxX &&
                                g_portRecordsUnk.reveals[g_mouseXInt].mapY < g_charts[g_ports[port].chartList[chartSlot]].maxY && g_portRecordsUnk.reveals[g_mouseXInt].revealLevelUnk <= g_player.chartLevel[g_ports[port].chartList[chartSlot]])
                        g_portRecordsUnk.reveals[g_mouseXInt].revealed = 1;
                    if (g_portRecordsUnk.reveals[g_mouseXInt + 30].mapX > g_charts[g_ports[port].chartList[chartSlot]].minX &&
                        g_portRecordsUnk.reveals[g_mouseXInt + 30].mapY > g_charts[g_ports[port].chartList[chartSlot]].minY &&
                            g_portRecordsUnk.reveals[g_mouseXInt + 30].mapX < g_charts[g_ports[port].chartList[chartSlot]].maxX && g_portRecordsUnk.reveals[g_mouseXInt + 30].mapY < g_charts[g_ports[port].chartList[chartSlot]].maxY && g_portRecordsUnk.reveals[g_mouseXInt + 30].revealLevelUnk <= g_player.chartLevel[g_ports[port].chartList[chartSlot]])
                        g_portRecordsUnk.reveals[g_mouseXInt + 30].revealed = 1;
                }
                for (g_mouseXInt = chartSlot; g_mouseXInt < g_chartCount; g_mouseXInt++)
                    g_ports[port].chartList[g_mouseXInt] = g_ports[port].chartList[g_mouseXInt + 1];
                g_chartCount--;
            }
            return 1;
        }
        if (g_mouseXInt > 0xfe && g_mouseYInt > 0x7e && g_mouseXInt < 0x11e && g_mouseYInt < 0x8e) {
            DrawSmallPanel(0xfe, 0x7e, 4, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0x104, 0x84, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawAreYouSurePrompt();
            return 0;
        }
    }
}

/* FUNCTION: HST 0x000210B2 */
void GenerateHelmsmen(char count, int port)
{
    char i;

    for (i = 0; i < count; i++) {
        g_helmsmen[i].skill = (g_ports[port].sizeLevelUnk + 1) * 5;
        g_helmsmen[i].skill += RandomBelow(5 * (9 - g_ports[port].sizeLevelUnk) + 50);
        g_helmsmen[i].wage = g_helmsmen[i].skill / 2 + 50;
    }
}

/* FUNCTION: HST 0x00021154 */
void DrawHireScreen(void)
{
    char text[44];
    int i;

    DrawPanel(0, 0, 20, g_helmsmanCount + 4, 1);
    DrawText("Hire", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("Skill", g_messageArea, g_drawSurface, 0x46, 10, NULL, 0);
    DrawText("Asking", g_messageArea, g_drawSurface, 0xc8, 10, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 10, 20, 0x136, 20, 0xff, NULL);
    for (i = 0; i < g_helmsmanCount; i++) {
        DrawSmallPanel(10, 16 * i + 26, 2, 2, 3);
        if (g_helmsmen[i].skill < 0x15)
            DrawText("poor", g_messageArea, g_drawSurface, 0x46, 16 * i + 30, NULL, 0);
        else if (g_helmsmen[i].skill < 0x33)
            DrawText("average", g_messageArea, g_drawSurface, 0x46, 16 * i + 30, NULL, 0);
        else if (g_helmsmen[i].skill < 0x4c)
            DrawText("good", g_messageArea, g_drawSurface, 0x46, 16 * i + 30, NULL, 0);
        else if (g_helmsmen[i].skill < 0x5b)
            DrawText("very good", g_messageArea, g_drawSurface, 0x46, 16 * i + 30, NULL, 0);
        else if (g_helmsmen[i].skill < 0x65)
            DrawText("excellent", g_messageArea, g_drawSurface, 0x46, 16 * i + 30, NULL, 0);
        g_helmsmen[i].wage = g_helmsmen[i].skill / 2 + 50;
        itoa(g_helmsmen[i].wage, text, 10);
        DrawText(text, g_messageArea, g_drawSurface, 0xc8, 16 * i + 30, NULL, 0);
    }
    DrawSmallPanel(0x88, 16 * g_helmsmanCount + 30, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0x8e, 16 * g_helmsmanCount + 36, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00021397 */
int ConfirmHireHelmsman(int slot)
{
    char text[80];

    DrawPanel(0, 16 * g_helmsmanCount + 48, 20, 4, 1);
    strcpy(text, "Skill");
    strcat(text, " ");
    if (g_helmsmen[slot].skill < 0x15)
        strcat(text, "poor");
    else if (g_helmsmen[slot].skill < 0x33)
        strcat(text, "average");
    else if (g_helmsmen[slot].skill < 0x4c)
        strcat(text, "good");
    else if (g_helmsmen[slot].skill < 0x5b)
        strcat(text, "very good");
    else if (g_helmsmen[slot].skill < 0x65)
        strcat(text, "excellent");
    DrawText(text, g_messageArea, g_drawSurface, 0x28, 16 * g_helmsmanCount + 58, NULL, 0);
    sprintf(text, "%s %d", "Asking:", g_helmsmen[slot].wage);
    DrawText(text, g_messageArea, g_drawSurface, 0xc8, 16 * g_helmsmanCount + 58, NULL, 0);
    DrawText("Hire Helmsman?", g_messageArea, g_drawSurface, 0x65, 16 * g_helmsmanCount + 68, NULL, 0);
    DrawSmallPanel(0x69, 16 * g_helmsmanCount + 81, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x78, 16 * g_helmsmanCount + 87, NULL, 0);
    DrawSmallPanel(0x9b, 16 * g_helmsmanCount + 81, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xad, 16 * g_helmsmanCount + 87, NULL, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0x69 && 16 * g_helmsmanCount + 81 < g_mouseYInt && g_mouseXInt < 0x99 && 16 *
            g_helmsmanCount + 97 > g_mouseYInt) {
            slot = 1;
            DrawSmallPanel(0x69, 16 * g_helmsmanCount + 81, 6, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x78, 16 * g_helmsmanCount + 87, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x69, 16 * g_helmsmanCount + 81, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x78, 16 * g_helmsmanCount + 87, NULL, 0);
            ShowSurface(g_drawSurface);
            break;
        }
        if (g_mouseXInt > 0x9b && 16 * g_helmsmanCount + 81 < g_mouseYInt && g_mouseXInt < 0xcb && 16 *
            g_helmsmanCount + 97 > g_mouseYInt) {
            slot = 0;
            DrawSmallPanel(0x9b, 16 * g_helmsmanCount + 81, 6, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xad, 16 * g_helmsmanCount + 87, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x9b, 16 * g_helmsmanCount + 81, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0xad, 16 * g_helmsmanCount + 87, NULL, 0);
            ShowSurface(g_drawSurface);
            break;
        }
    }
    CopySurface(g_panelImageUnk, g_drawSurface);
    return slot;
}
