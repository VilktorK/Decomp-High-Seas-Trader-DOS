/* Part p2BD43 of the area game (unit u10B8B): the chart screen (BrowseCharts), the repair entry
 * (RepairShipIfSupplies), the rank medals (ShowTitles), the guild ratings screen (ShowGuildRatings) and
 * the log menu (DrawLogMenu). The original is the code at 0x2BD43 to 0x2CF5E.
 */
#include <conio.h>
#include <stdio.h>
#include <string.h>
#include "hw.h"

#include "hst.h"

/* FUNCTION: HST 0x0002BD43 */
void BrowseCharts(void)
{
    int scrollStep;
    int viewX;
    int viewY;
    int i;
    char worldResult;

    scrollStep = (g_scrollSpeed + 1) * 10;
    LoadLbm("chart1.lbm", g_sceneImage, 0);
    LoadLbm("chart3.lbm", g_seaViewImage, 0);
    CopySurface(g_sceneImage, g_drawSurface);
    viewX = (g_playerX >> 6) - 0x62;
    viewY = (g_playerY >> 6) - 0x53;
    if (viewX < 0)
        viewX = 0;
    if (viewY < 0)
        viewY = 0;
    /* The clamps to 800 and 250 are written as x -= x - K: the original does lea and sub (at 0x2BDC7 and 0x2BDDC). */
    if (viewX + 0xc4 > 0x3e4)
        viewX -= viewX - 800;
    if (viewY + 0xc8 > 0x1c2)
        viewY -= viewY - 0xfa;
    if (g_selectedPort > -1)
        ShowPortInfoAt(g_portInfos[g_selectedPort].mapX, g_portInfos[g_selectedPort].mapY);
    PlayMusic("chart2.xmi");
    DrawSeaButtons();
    DrawSeaMapView(viewX, viewY);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt < 5 || g_mouseXInt > 0x13b || g_mouseYInt < 5 || g_mouseYInt > 0xc3) {
            if (g_mouseXInt > 0x13b && viewX < 800)
                viewX = viewX + scrollStep;
            if (g_mouseXInt < 5 && viewX > 0)
                viewX = viewX - scrollStep;
            if (g_mouseYInt > 0xc3 && viewY < 0x11b)
                viewY = viewY + scrollStep;
            if (g_mouseYInt < 5 && viewY > 0)
                viewY = viewY - scrollStep;
            if (viewX + 0xc4 > 0x3e4)
                viewX -= viewX - 800;
            if (viewY + 0xc8 > 0x1c2)
                viewY -= viewY - 0xfa;
            if (viewX < 0)
                viewX = 0;
            if (viewY < 0)
                viewY = 0;
            DrawSeaMapView(viewX, viewY);
        }
        if (g_mouseLeftHeld != 0) {
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseXInt > 0x122 && g_mouseYInt > 0xb1 && g_mouseXInt < 0x139 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0x122, 0xb1, 3, 2, 4);
                DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x127, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x122, 0xb1, 3, 2, 3);
                DrawText("DONE", g_smallFont, g_drawSurface, 0x127, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                LoadLbm("cabin.lbm", g_sceneImage, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                PlayMusic("cabin.xmi");
                ShowSurface(g_drawSurface);
                return;
            }
            if (g_mouseXInt > 0xca && g_mouseYInt > 0xb1 && g_mouseXInt < 0xe9 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0xca, 0xb1, 4, 2, 4);
                DrawTextInColor(0x2c, "WORLD", g_smallFont, g_drawSurface, 0xd0, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0xca, 0xb1, 4, 2, 3);
                DrawText("WORLD", g_smallFont, g_drawSurface, 0xd0, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                worldResult = ShowWorldMap(0);
                FadeOutPalette(0);
                if (worldResult != 0) {
                    viewX = g_seaViewX;
                    viewY = g_seaViewY;
                }
                CopySurface(g_sceneImage, g_drawSurface);
                DrawSeaButtons();
                DrawSeaMapView(viewX, viewY);
                FadeInPalette(g_palette, 0);
            }
            if (g_mouseXInt > 0x10a && g_mouseYInt > 0xb1 && g_mouseXInt < 0x121 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0x10a, 0xb1, 3, 2, 4);
                DrawTextInColor(0x2c, "LIST", g_smallFont, g_drawSurface, 0x110, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x10a, 0xb1, 3, 2, 3);
                DrawText("LIST", g_smallFont, g_drawSurface, 0x10e, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                RunPortListScreen();
                LoadLbm("chart1.lbm", g_sceneImage, 0);
                CopySurface(g_sceneImage, g_drawSurface);
                ShowPortInfoAt(g_portInfos[g_selectedPort].mapX, g_portInfos[g_selectedPort].mapY);
                DrawSeaButtons();
                viewX = g_seaViewX;
                viewY = g_seaViewY;
                DrawSeaMapView(viewX, viewY);
            }
            if (g_mouseXInt > 0 && g_mouseYInt > 0 && g_mouseXInt < 0xc4 && g_mouseYInt < 0xc8
                && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                ShowPortInfoAt(g_mouseXInt + viewX, g_mouseYInt + viewY);
                DrawSeaButtons();
                DrawSeaMapView(viewX, viewY);
            }
            if (g_mouseXInt > 0xea && g_mouseYInt > 0xb1 && g_mouseXInt < 0x109 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0xea, 0xb1, 4, 2, 4);
                DrawTextInColor(0x2c, "COURSE", g_smallFont, g_drawSurface, 0xef, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0xea, 0xb1, 4, 2, 3);
                DrawText("COURSE", g_smallFont, g_drawSurface, 0xef, 0xb7, 0, 0);
                ShowSurface(g_drawSurface);
                /* The original clears records 2 to 11 (displacement 0xB8C50 + 8 * edx, edx 1 to 10), not 1 to 10:
                 * record 1 is left as it was. That is the original's behaviour. */
                for (i = 1; i < 11; i++) {
                    g_player.routePoints[i + 1].mapX = -1;
                    g_player.routePoints[i + 1].mapY = -1;
                }
                g_hasRoute = 0;
                PlotCourse();
                if (g_routeRequested != 0)
                    return;
                DrawSeaButtons();
                ShowSurface(g_drawSurface);
                viewX = g_seaViewX;
                viewY = g_seaViewY;
            }
        }
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
    }
}

/* FUNCTION: HST 0x0002C450 */
void RepairShipIfSupplies(void)
{
    if (g_player.sailcloth != 0)
        RunRepairScreen();
    else if (g_player.planks != 0)
        RunRepairScreen();
}

/* FUNCTION: HST 0x0002C479 */
void ShowTitles(void)
{
    char palette[768];

    FadeOutPalette(0);
    LoadPaletteFile(palette, "medals1.pal");
    LoadLbm("medals1.lbm", g_drawSurface, 0);
    LoadLbm("medals2.lbm", g_panelImageUnk, 0);
    if (g_player.rank > 0)
        CopySurfaceRectTransparent(g_panelImageUnk, 0, 10, 0x44, 0x6f, g_drawSurface, 0x12, 0xc);
    if (g_player.rank > 1)
        CopySurfaceRectTransparent(g_panelImageUnk, 0x44, 9, 0x53, 0xa5, g_drawSurface, 0x42, 0xd);
    if (g_player.rank > 2)
        CopySurfaceRectTransparent(g_panelImageUnk, 0x97, 0xb, 0x4e, 0xb1, g_drawSurface, 0x98, 0xb);
    if (g_player.rank > 3)
        CopySurfaceRectTransparent(g_panelImageUnk, 0xe5, 0xc, 0x58, 0x77, g_drawSurface, 0xce, 0xb);
    DrawText("Click to Exit", g_textFont, g_drawSurface, 0x7e, 0xbe, 0, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(palette, 0);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
    } while (g_mouseLeftHeld == 0 && g_mouseRightHeld == 0);
    FadeOutPalette(0);
    LoadLbm("plaque.lbm", g_panelImageUnk, 0);
}

/* FUNCTION: HST 0x0002C63B */
void ShowGuildRatings(void)
{
    int average;
    int honorNeeded;
    int barHeight;
    int value;
    int averageNeeded;
    char rankName[20];
    char text[80];
    int estateIndex;
    int treasureMin;

    if (g_player.daring > 100.0f)
        g_player.daring = 100.0f;
    if (g_player.honor > 100.0f)
        g_player.honor = 100.0f;
    if (g_player.scoreUnk > 100.0f)
        g_player.scoreUnk = 100.0f;
    if (g_player.nobility > 100.0f)
        g_player.nobility = 100.0f;
    if (g_player.daring < 0.0f) {
        printf("daring=%f\n", g_player.daring);
        g_player.daring = 0.0f;
    }
    if (g_player.honor < 0.0f)
        g_player.honor = 0.0f;
    if (g_player.scoreUnk < 0.0f)
        g_player.scoreUnk = 0.0f;
    if (g_player.nobility < 0.0f)
        g_player.nobility = 0.0f;
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "ratings.pal");
    LoadLbm("ratings.lbm", g_drawSurface, 0);
    if (g_player.daring > 99.0f) {
        CopySurfaceRectTransparent(g_panelImageUnk, 0x43, 0x23, 0xb, 7, g_drawSurface, 0x3c, 0x11);
    } else {
        barHeight = 100.0f - g_player.daring + 28.0f;
        CopySurfaceRectTransparent(g_panelImageUnk, 0, 0x1f, 0x10, 0x10, g_drawSurface, 0x41, barHeight);
    }
    if (g_player.honor > 99.0f) {
        CopySurfaceRectTransparent(g_panelImageUnk, 0x52, 0x23, 0xb, 7, g_drawSurface, 0x7a, 0x11);
    } else {
        barHeight = 100.0f - g_player.honor + 28.0f;
        CopySurfaceRectTransparent(g_panelImageUnk, 0x10, 0x1f, 0x10, 0x10, g_drawSurface, 0x7c, barHeight);
    }
    if (g_player.scoreUnk > 99.0f) {
        CopySurfaceRectTransparent(g_panelImageUnk, 0x62, 0x23, 0xb, 7, g_drawSurface, 0xba, 0x11);
    } else {
        barHeight = 100.0f - g_player.scoreUnk + 28.0f;
        CopySurfaceRectTransparent(g_panelImageUnk, 0x20, 0x1f, 0x10, 0x10, g_drawSurface, 0xbc, barHeight);
    }
    if (g_player.nobility > 99.0f) {
        CopySurfaceRectTransparent(g_panelImageUnk, 0x72, 0x23, 0xb, 7, g_drawSurface, 0xfa, 0x11);
    } else {
        barHeight = 100.0f - g_player.nobility + 28.0f;
        CopySurfaceRectTransparent(g_panelImageUnk, 0x30, 0x1f, 0x10, 0x10, g_drawSurface, 0xf8, barHeight);
    }
    CopyRankTitle(text, g_player.rank);
    DrawText(text, g_textFont, g_drawSurface, 0x6a, 5, 0, 0);
    DrawText("Daring", g_textFont, g_drawSurface, 0x2b, 0x91, 0, 0);
    value = g_player.daring;
    sprintf(text, "%d", value);
    DrawText(text, g_textFont, g_drawSurface, 0x38, 0x9c, 0, 0);
    DrawText("Honor", g_textFont, g_drawSurface, 0x6f, 0x91, 0, 0);
    value = g_player.honor;
    sprintf(text, "%d", value);
    DrawText(text, g_textFont, g_drawSurface, 0x79, 0x9c, 0, 0);
    DrawText("Loyalty", g_textFont, g_drawSurface, 0xaa, 0x91, 0, 0);
    value = g_player.scoreUnk;
    sprintf(text, "%d", value);
    DrawText(text, g_textFont, g_drawSurface, 0xb8, 0x9c, 0, 0);
    DrawText("Nobility", g_textFont, g_drawSurface, 0xeb, 0x91, 0, 0);
    value = (int)g_player.nobility;
    sprintf(text, "%d", value);
    DrawText(text, g_textFont, g_drawSurface, 0xfa, 0x9c, 0, 0);
    CopyRankTitle(rankName, g_player.rank + 1);
    switch (g_player.rank + 1) {
    case 1:
        honorNeeded = 0xf;
        averageNeeded = 0x19;
        treasureMin = 0;
        estateIndex = 0;
        break;
    case 2:
        honorNeeded = 0x19;
        averageNeeded = 0x23;
        treasureMin = 1;
        estateIndex = 1;
        break;
    case 3:
        honorNeeded = 0x23;
        averageNeeded = 0x2d;
        treasureMin = 3;
        estateIndex = 2;
        break;
    case 4:
        honorNeeded = 0x2d;
        averageNeeded = 0x37;
        treasureMin = 4;
        estateIndex = 2;
        break;
    case 5:
        honorNeeded = 0x37;
        averageNeeded = 0x41;
        treasureMin = 6;
        estateIndex = 3;
        break;
    }
    sprintf(text, "%s %d", "HONOR, LOYALTY AND NOBILITY NEEDED:", honorNeeded);
    DrawTextInColor(0x23, text, g_smallFont, g_drawSurface, 0x32, 0xaf, 0, 0);
    sprintf(text, "%s %d", "AVERAGE NEEDED:", averageNeeded);
    DrawTextInColor(0x23, text, g_smallFont, g_drawSurface, 0xc9, 0xaf, 0, 0);
    switch (estateIndex) {
    case 0:
        strcpy(rankName, "NONE");
        break;
    case 1:
        strcpy(rankName, "SMALL");
        break;
    case 2:
        strcpy(rankName, "MEDIUM");
        break;
    case 3:
        strcpy(rankName, "LARGE");
        break;
    }
    sprintf(text, "%s %s", "MIN. ESTATE:", rankName);
    DrawTextInColor(0x23, text, g_smallFont, g_drawSurface, 0x32, 0xb9, 0, 0);
    sprintf(text, "%s %d", "MIN. TREASURE:", treasureMin);
    DrawTextInColor(0x23, text, g_smallFont, g_drawSurface, 0x86, 0xb9, 0, 0);
    average = ((float)((int)(((float)((int)(((float)((int)g_player.honor)) + g_player.scoreUnk))) + g_player.nobility))) + g_player.daring;
    average = average / 4;
    sprintf(text, "%s %d", "AVERAGE NOW:", average);
    DrawTextInColor(0x23, text, g_smallFont, g_drawSurface, 0xd3, 0xb9, 0, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
    } while (g_mouseLeftHeld == 0 && g_mouseRightHeld == 0);
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "cabin.pal");
}

/* FUNCTION: HST 0x0002CDDD */
void DrawLogMenu(void)
{
    DrawPanel(0x56, 0xe, 10, 8, 1);
    DrawSmallPanel(0x60, 0x17, 2, 2, 3);
    DrawText("Trading Log", g_messageArea, g_drawSurface, 0x74, 0x1b, 0, 0);
    DrawSmallPanel(0x60, 0x28, 2, 2, 3);
    DrawText("Journal", g_messageArea, g_drawSurface, 0x74, 0x2c, 0, 0);
    DrawSmallPanel(0x60, 0x39, 2, 2, 3);
    DrawText("Events Log", g_messageArea, g_drawSurface, 0x74, 0x3d, 0, 0);
    DrawSmallPanel(0x60, 0x4a, 2, 2, 3);
    DrawText("Crew Log", g_messageArea, g_drawSurface, 0x74, 0x4e, 0, 0);
    DrawSmallPanel(0x60, 0x5b, 2, 2, 3);
    DrawText("Records Log", g_messageArea, g_drawSurface, 0x74, 0x5f, 0, 0);
    DrawSmallPanel(0x8e, 0x72, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x94, 0x78, 0, 0);
    ShowSurface(g_drawSurface);
}
