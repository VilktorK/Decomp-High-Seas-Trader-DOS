#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include "hw.h"
#include "hst.h"

/* The port list is 62 entries of 24 bytes: the name, and at offset 20 the port index that PlacePortPopup opens. */

/* FUNCTION: HST 0x0002A09C */
void RunPortListScreen(void)
{
    char entries[62 * 24];
    int revealedCount;
    int firstIndex;
    int portSlot;
    int viewX;
    int viewY;
    int i;

    firstIndex = 0;
    revealedCount = 0;
    for (i = 0; i < 62; i++) {
        entries[i * 24] = 0;
        if (g_portInfos[i].revealed != 0)
            revealedCount++;
    }
    BuildRevealedPortList(entries);
    FillSurfaceRect(g_drawSurface, 0, 0, 0x140, 0xc8, 0, NULL);
    DrawPanel(0, 0, 0x14, 0xc, 2);
    CopySurface(g_drawSurface, g_sceneImage);
    DrawPortListPage(firstIndex, entries, revealedCount);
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
            HW_IDLE();
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0x77 && g_mouseYInt > 0xa5 && g_mouseXInt < 0xc6 && g_mouseYInt < 0xb4) {
            DrawSmallPanel(0x77, 0xa5, 10, 2, 2);
            DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x95, 0xab, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x77, 0xa5, 10, 2, 1);
            DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x95, 0xab, NULL, 0);
            ShowSurface(g_drawSurface);
            return;
        }
        if (g_mouseXInt > 0x47 && g_mouseYInt > 0xa5 && g_mouseXInt < 0x76 && g_mouseYInt < 0xb4 && firstIndex > 0x1d) {
            DrawSmallPanel(0x47, 0xa5, 6, 2, 2);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x57, 0xab, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x47, 0xa5, 6, 2, 1);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x57, 0xab, NULL, 0);
            ShowSurface(g_drawSurface);
            firstIndex -= 30;
            DrawPortListPage(firstIndex, entries, revealedCount);
        }
        if (g_mouseXInt > 0xc7 && g_mouseYInt > 0xa5 && g_mouseXInt < 0xf6 && g_mouseYInt < 0xb4) {
            if (firstIndex + 30 <= revealedCount) {
                DrawSmallPanel(0xc7, 0xa5, 6, 2, 2);
                DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xd7, 0xab, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0xc7, 0xa5, 6, 2, 1);
                DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xd7, 0xab, NULL, 0);
                ShowSurface(g_drawSurface);
                firstIndex += 30;
                DrawPortListPage(firstIndex, entries, revealedCount);
            }
        }
        if (g_mouseYInt < 0xa0) {
            portSlot = (g_mouseYInt - 10) / 10;
            portSlot += firstIndex / 30 * 30;
            if (g_mouseXInt > 0xa0)
                portSlot += 15;
            if (portSlot < revealedCount) {
                PlacePortPopup(*((int *)(entries + portSlot * 24 + 20)));
            } else {
                viewX = (g_playerX >> 6) - 0x62;
                viewY = (g_playerY >> 6) - 0x53;
                if (viewX < 0)
                    viewX = 0;
                if (viewY < 0)
                    viewY = 0;
                if (viewX + 196 > 996)
                    viewX -= viewX + 196 - 996;
                if (viewY + 200 > 450)
                    viewY -= viewY + 200 - 450;
                g_seaViewX = viewX;
                g_seaViewY = viewY;
            }
            return;
        }
    }
}

/* FUNCTION: HST 0x0002A547 */
void ShowPortInfoAt(int mapX, int mapY)
{
    int i;
    int event;
    unsigned int sizeLevel;
    char raided;
    char goodA[20];
    char goodB[20];
    char text[52];

    raided = 0;
    CopySurfaceRect(g_sceneImage, 0xc4, 0, 0x7c, 0xc8, g_drawSurface, 0xc4, 0);
    for (i = 0; i < 62; i++) {
        if (mapX - 5 < g_portInfos[i].mapX && mapY - 5 < g_portInfos[i].mapY && mapX + 5 > g_portInfos[i].mapX
            && mapY + 5 > g_portInfos[i].mapY)
            break;
    }
    if (i == 62)
        return;
    if (g_portInfos[i].revealed != 1)
        return;
    g_selectedPort = i;
    DrawText(g_ports[i].name, g_messageArea, g_drawSurface, 0xcd, 0x16, NULL, 0);
    switch (g_ports[i].sizeUnk) {
    case 0:
        strcpy(text, "Holland");
        break;
    case 1:
        strcpy(text, "England");
        break;
    case 2:
        strcpy(text, "Spain");
        break;
    case 3:
        strcpy(text, "France");
        break;
    case 4:
        strcpy(text, "Portugal");
        break;
    case 5:
        strcpy(text, "Neutral");
        break;
    }
    DrawText(text, g_messageArea, g_drawSurface, 0xcd, 0x39, NULL, 0);
    sizeLevel = g_ports[i].sizeLevelUnk;
    switch (sizeLevel) {
    case 0:
    case 1:
        strcpy(text, "Outpost");
        break;
    case 2:
    case 3:
        strcpy(text, "Settlement");
        break;
    case 4:
    case 5:
        strcpy(text, "Village");
        break;
    case 6:
    case 7:
        strcpy(text, "Town");
        break;
    case 8:
    case 9:
        strcpy(text, "City");
        break;
    }
    DrawText(text, g_messageArea, g_drawSurface, 0xcd, 0x5c, NULL, 0);
    for (event = 0; event < 12; event++) {
        if (i == g_portEvents[event].port) {
            if (g_portEvents[event].eventType == 5) {
                DrawText("Raided by pirates", g_messageArea, g_drawSurface, 0xcd, 0xa2, NULL, 0);
                raided = 1;
            } else if (g_portEvents[event].eventType == 6) {
                DrawText("Under Attack", g_messageArea, g_drawSurface, 0xcd, 0xa2, NULL, 0);
                raided = 1;
            }
            break;
        }
    }
    if (raided == 0)
        DrawText("None", g_messageArea, g_drawSurface, 0xcd, 0xa2, NULL, 0);
    if (g_portInfos[i].panelGoodUnk == -1)
        strcpy(goodA, "None");
    else
        CopyGoodName(goodA, g_portInfos[i].panelGoodUnk);
    if (g_portInfos[i].panelGoodBUnk > -1)
        CopyGoodName(goodB, g_portInfos[i].panelGoodBUnk);
    DrawText(goodA, g_messageArea, g_drawSurface, 0xcd, 0x7f, NULL, 0);
    if (g_portInfos[i].panelGoodBUnk > -1)
        DrawText(goodB, g_messageArea, g_drawSurface, 0xcd, 0x8a, NULL, 0);
}

/* FUNCTION: HST 0x0002A897 */
void DrawSeaMapView(int viewX, int viewY)
{
    int x;
    int y;
    int i;
    int ringRow;
    int ringCol;
    int startCol;
    int cell;
    int outRow;
    int outCol;
    char monthText[40];
    char yearText[12];
    char pixelUnk;

    ringCol = viewX & 0x3f;
    ringRow = viewY & 0x3f;
    startCol = ringCol;
    outRow = 0;
    for (y = viewY; y < viewY + 200; y++) {
        outCol = 0;
        for (x = viewX; x < viewX + 196; x++) {
            cell = HW_SEA_CELL(x, y);
            if (cell > 20 && cell < 24) {
                pixelUnk = g_seaViewImage[ringCol + ringRow * 320] - 9;
                g_drawSurface[outCol + outRow * 320] = pixelUnk;
            } else {
                if (cell == 250) {
                    g_drawSurface[outCol + outRow * 320] = g_seaViewImage[ringCol + ringRow * 320] - 6;
                } else if (cell == 254) {
                    g_drawSurface[outCol + outRow * 320] = g_seaViewImage[ringCol + ringRow * 320] - 3;
                } else if (cell != 0 && !(cell > 199 && cell < 212)) {
                    g_drawSurface[outCol + outRow * 320] = g_seaViewImage[ringCol + ringRow * 320];
                } else {
                    pixelUnk = g_seaViewImage[ringCol + ringRow * 320] - 9;
                    g_drawSurface[outCol + outRow * 320] = pixelUnk;
                }
            }
            ringCol++;
            if (ringCol == 0x40)
                ringCol = 0;
            outCol++;
        }
        ringRow++;
        if (ringRow == 0x40)
            ringRow = 0;
        ringCol = startCol;
        outRow++;
    }

    for (i = 0; i < 62; i++) {
        if (i == g_selectedPort) {
            PutSprite(3, g_portSprites, g_drawSurface, g_portInfos[i].mapX - viewX - 1,
                      g_portInfos[i].mapY - viewY - 1, &g_chartClipRect);
        } else if (g_portInfos[i].revealed != 0) {
            PutSprite(2, g_portSprites, g_drawSurface, g_portInfos[i].mapX - viewX - 1,
                      g_portInfos[i].mapY - viewY - 1, &g_chartClipRect);
        }
    }
    for (i = 0; i < 30; i++) {
        if (g_portRecordsUnk.reveals[i].revealed != 0) {
            PutSprite(2, g_chartSprites, g_drawSurface, g_portRecordsUnk.reveals[i].mapX - viewX - 7,
                      g_portRecordsUnk.reveals[i].mapY - viewY - 4, &g_chartClipRect);
        }
        if (g_portRecordsUnk.reveals[i + 30].revealed != 0) {
            PutSprite(0, g_chartSprites, g_drawSurface, g_portRecordsUnk.reveals[i + 30].mapX - viewX - 7,
                      g_portRecordsUnk.reveals[i + 30].mapY - viewY - 4, &g_chartClipRect);
        }
    }
    for (i = 0; i < 100; i++) {
        if (g_chartMarkers[i].chartIndex != -1) {
            PutSprite(1, g_chartSprites, g_drawSurface, g_chartMarkers[i].mapX - viewX - 7,
                      g_chartMarkers[i].mapY - viewY - 4, &g_chartClipRect);
        }
    }
    for (i = 0; i < 68; i++) {
        PutSprite(g_seaMarkers[i].spriteIndex, g_markerSpritesUnk, g_drawSurface, g_seaMarkers[i].mapX - viewX,
                  g_seaMarkers[i].mapY - viewY, &g_chartClipRect);
    }
    if (g_hasRoute != 0) {
        for (i = 1; i < 11; i++) {
            if (g_player.routePoints[i + 1].mapX != -1) {
                PutSprite(3, g_shipSprites, g_drawSurface, g_player.routePoints[i + 1].mapX - viewX - 4,
                          g_player.routePoints[i + 1].mapY - viewY - 4, &g_chartClipRect);
                DrawSurfaceLine(g_drawSurface, g_player.routePoints[i].mapX - viewX, g_player.routePoints[i].mapY - viewY,
                                g_player.routePoints[i + 1].mapX - viewX, g_player.routePoints[i + 1].mapY - viewY, 10,
                                &g_chartClipRect);
            }
        }
    }
    PutSprite(2, g_shipSprites, g_drawSurface, (g_playerX >> 6) - viewX - 5, (g_playerY >> 6) - viewY - 5,
              &g_chartClipRect);
    if (g_inVoyageLeg == 1) {
        CopySurfaceRect(g_sceneImage, 0xc4, 7, 0x7c, 0x42, g_drawSurface, 0xc4, 7);
        DrawText("First Mate is", g_messageArea, g_drawSurface, 0xcf, 10, NULL, 0);
        DrawText("sailing.", g_messageArea, g_drawSurface, 0xcf, 20, NULL, 0);
        /* As in DrawSeaDate, the month 255 leaves monthText unset: empty at the first draw, then the text of the draw
         * before, until a ceil call in CalcPlayerMoveDelay stores a double with a zero low byte there. */
        HW_LEFT_TEXT(monthText, g_leftChartText);
        HW_LEFT(monthText[4], 0);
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
        HW_LEAVE_TEXT(g_leftChartText, monthText);
        DrawText(monthText, g_messageArea, g_drawSurface, 0xcf, 0x32, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0002AE0F */
void ResetRoute(void)
{
    int i;

    for (i = 1; i < 12; i++) {
        g_player.routePoints[i + 1].mapX = -1;
        g_player.routePoints[i + 1].mapY = -1;
    }
    g_player.routePoints[1].mapX = g_playerX >> 6;
    g_player.routePoints[1].mapY = g_playerY >> 6;
    g_routeIndexUnk = 1;
    g_hasRoute = 0;
}
