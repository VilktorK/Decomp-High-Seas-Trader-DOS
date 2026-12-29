/* Part p2AE65 of the area game: the buttons of the course screen and of the sea map, and the course screen
 * itself. PlotCourse shows the chart, lets the player scroll it and plot up to ten waypoints, and runs the
 * FIRST MATE, CANCEL, WORLD, LIST and DONE buttons. The original is the code at 0x2AE65 to 0x2BC3A.
 */
#include <conio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0002AE65 */
void DrawCourseButtons(void)
{
    DrawSmallPanel(0xce, 0x61, 0xd, 2, 3);
    DrawText("FIRST MATE", g_smallFont, g_drawSurface, 0xe6, 0x67, 0, 0);
    DrawSmallPanel(0xce, 0x81, 0xd, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0xf7, 0x87, 0, 0);
    DrawSmallPanel(0xd2, 0xb1, 4, 2, 3);
    DrawText("WORLD", g_smallFont, g_drawSurface, 0xd8, 0xb7, 0, 0);
    DrawSmallPanel(0xf2, 0xb1, 4, 2, 3);
    DrawText("LIST", g_smallFont, g_drawSurface, 0xfc, 0xb7, 0, 0);
    DrawSmallPanel(0x112, 0xb1, 4, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x119, 0xb7, 0, 0);
}

/* FUNCTION: HST 0x0002AFAE */
void PlotCourse(void)
{
    int waypoint;
    int scrollStep;
    int viewX;
    int viewY;
    char worldShown;
    char waypointText[3];
    int blocked;

    scrollStep = (g_scrollSpeed + 1) * 10;
    waypoint = 1;
    LoadLbm("chart2.lbm", g_sceneImage, 0);
    CopySurface(g_sceneImage, g_drawSurface);
    ResetRoute();
    viewX = (g_playerX >> 6) - 98;
    viewY = (g_playerY >> 6) - 83;
    if (viewX < 0)
        viewX = 0;
    if (viewY < 0)
        viewY = 0;
    if (viewX + 196 > 996)
        viewX -= viewX + 196 - 996;
    if (viewY + 200 > 450)
        viewY -= viewY + 200 - 450;
    DrawText("Current Waypoint", g_messageArea, g_drawSurface, 0xcd, 0xe, 0, 0);
    DrawText("Waypoints Left", g_messageArea, g_drawSurface, 0xd7, 0x34, 0, 0);
    itoa(waypoint, waypointText, 10);
    DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x1a, 0, 0);
    itoa(10 - waypoint, waypointText, 10);
    DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x40, 0, 0);
    DrawCourseButtons();
    DrawSeaMapView(viewX, viewY);
    while (1) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            if (g_mouseXInt < 5 || g_mouseXInt > 0x13b || g_mouseYInt < 5 || g_mouseYInt > 0xc3) {
                CopySurfaceRect(g_sceneImage, 0, 0, 0xc3, 0xc7, g_drawSurface, 0, 0);
                if (g_mouseXInt > 0x13b && viewX < 800)
                    viewX += scrollStep;
                if (g_mouseXInt < 5 && viewX > 0)
                    viewX -= scrollStep;
                if (g_mouseYInt > 0xc3 && viewY < 0x11b)
                    viewY += scrollStep;
                if (g_mouseYInt < 5 && viewY > 0)
                    viewY -= scrollStep;
                if (viewX + 196 > 996)
                    viewX -= viewX + 196 - 996;
                if (viewY + 200 > 450)
                    viewY -= viewY + 200 - 450;
                if (viewX < 0)
                    viewX = 0;
                if (viewY < 0)
                    viewY = 0;
                DrawSeaMapView(viewX, viewY);
            }
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt > 0xce && g_mouseYInt > 0x61 && g_mouseXInt < 0x136 && g_mouseYInt < 0x71
            && g_hasRoute != 0) {
            DrawSmallPanel(0xce, 0x61, 0xd, 2, 4);
            DrawTextInColor(0x2c, "FIRST MATE", g_smallFont, g_drawSurface, 0xe6, 0x67, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xce, 0x61, 0xd, 2, 3);
            DrawText("FIRST MATE", g_smallFont, g_drawSurface, 0xe6, 0x67, 0, 0);
            ShowSurface(g_drawSurface);
            g_routeRequested = 1;
            g_skipPaletteUnk = 1;
            return;
        }
        if (g_mouseXInt > 0xce && g_mouseYInt > 0x81 && g_mouseXInt < 0x136 && g_mouseYInt < 0x91) {
            DrawSmallPanel(0xce, 0x81, 0xd, 2, 4);
            DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0xf7, 0x87, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xce, 0x81, 0xd, 2, 3);
            DrawText("CANCEL", g_smallFont, g_drawSurface, 0xf7, 0x87, 0, 0);
            g_buttonHeld = 1;
            waypoint = 1;
            ResetRoute();
            CopySurface(g_sceneImage, g_drawSurface);
            if (g_courseLampUnk != 0)
                FillSurfaceRect(g_drawSurface, 0x12a, 0xa8, 0x12c, 0xaa, 0x71, 0);
            if (g_stopAtPortUnk != 0)
                FillSurfaceRect(g_drawSurface, 0x12a, 0xb1, 0x12c, 0xb3, 0x71, 0);
            CopySurfaceRect(g_sceneImage, 0xc4, 0, 0x7c, 0x64, g_drawSurface, 0xc4, 0);
            DrawText("Current Waypoint", g_messageArea, g_drawSurface, 0xcd, 0xe, 0, 0);
            DrawText("Waypoints Left", g_messageArea, g_drawSurface, 0xd7, 0x34, 0, 0);
            itoa(waypoint, waypointText, 10);
            DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x1a, 0, 0);
            itoa(10 - waypoint, waypointText, 10);
            DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x40, 0, 0);
            DrawCourseButtons();
            DrawSeaMapView(viewX, viewY);
        }
        if (g_mouseXInt > 0xd2 && g_mouseYInt > 0xb1 && g_mouseXInt < 0xf2 && g_mouseYInt < 0xc1) {
            DrawSmallPanel(0xd2, 0xb1, 4, 2, 4);
            DrawTextInColor(0x2c, "WORLD", g_smallFont, g_drawSurface, 0xd8, 0xb7, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xd2, 0xb1, 4, 2, 3);
            DrawText("WORLD", g_smallFont, g_drawSurface, 0xd8, 0xb7, 0, 0);
            worldShown = ShowWorldMap(0);
            FadeOutPalette(0);
            if (worldShown != 0) {
                viewX = g_seaViewX;
                viewY = g_seaViewY;
            }
            CopySurface(g_sceneImage, g_drawSurface);
            if (waypoint < 11) {
                CopySurfaceRect(g_sceneImage, 0xc4, 0, 0x7c, 0x64, g_drawSurface, 0xc4, 0);
                DrawText("Current Waypoint", g_messageArea, g_drawSurface, 0xcd, 0xe, 0, 0);
                DrawText("Waypoints Left", g_messageArea, g_drawSurface, 0xd7, 0x34, 0, 0);
                itoa(waypoint, waypointText, 10);
                DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x1a, 0, 0);
                itoa(10 - waypoint, waypointText, 10);
                DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x40, 0, 0);
            }
            DrawCourseButtons();
            DrawSeaMapView(viewX, viewY);
            FadeInPalette(g_palette, 0);
        }
        if (g_mouseXInt > 0xf2 && g_mouseYInt > 0xb1 && g_mouseXInt < 0x112 && g_mouseYInt < 0xc1) {
            DrawSmallPanel(0xf2, 0xb1, 4, 2, 4);
            DrawTextInColor(0x2c, "LIST", g_smallFont, g_drawSurface, 0xfc, 0xb7, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xf2, 0xb1, 4, 2, 3);
            DrawText("LIST", g_smallFont, g_drawSurface, 0xfc, 0xb7, 0, 0);
            DoNothingUnk();
            RunPortListScreen();
            viewX = g_seaViewX;
            viewY = g_seaViewY;
            CopySurface(g_sceneImage, g_drawSurface);
            LoadLbm("chart2.lbm", g_sceneImage, 0);
            if (waypoint < 11) {
                CopySurfaceRect(g_sceneImage, 0xc4, 0, 0x7c, 0xc7, g_drawSurface, 0xc4, 0);
                DrawText("Current Waypoint", g_messageArea, g_drawSurface, 0xcd, 0xe, 0, 0);
                DrawText("Waypoints Left", g_messageArea, g_drawSurface, 0xd7, 0x34, 0, 0);
                itoa(waypoint, waypointText, 10);
                DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x1a, 0, 0);
                itoa(10 - waypoint, waypointText, 10);
                DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x40, 0, 0);
            }
            DrawCourseButtons();
            DrawSeaMapView(viewX, viewY);
        }
        if (g_mouseXInt > 0 && g_mouseYInt > 0 && g_mouseXInt < 0xc4 && g_mouseYInt < 0xc8 && waypoint < 10) {
            g_buttonHeld = 1;
            g_player.routePoints[waypoint + 1].mapX = g_mouseXInt + viewX;
            g_player.routePoints[waypoint + 1].mapY = g_mouseYInt + viewY;
            blocked = TraceSeaLine(g_player.routePoints[waypoint].mapX, g_player.routePoints[waypoint].mapY,
                                   g_player.routePoints[waypoint + 1].mapX, g_player.routePoints[waypoint + 1].mapY, 0);
            if (blocked == 0) {
                g_hasRoute = 1;
                waypoint++;
                if (waypoint < 11) {
                    CopySurfaceRect(g_sceneImage, 0xc4, 0, 0x7c, 0x5a, g_drawSurface, 0xc4, blocked);
                    DrawText("Current Waypoint", g_messageArea, g_drawSurface, 0xcd, 0xe, 0, 0);
                    DrawText("Waypoints Left", g_messageArea, g_drawSurface, 0xd7, 0x34, 0, 0);
                    itoa(waypoint, waypointText, 10);
                    DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x1a, 0, 0);
                    itoa(10 - waypoint, waypointText, 10);
                    DrawText(waypointText, g_messageArea, g_drawSurface, 0xf8, 0x40, 0, 0);
                }
                PlaySoundEffect(0x11);
                DrawSeaMapView(viewX, viewY);
            } else {
                g_player.routePoints[waypoint + 1].mapX = -1;
                g_player.routePoints[waypoint + 1].mapY = -1;
            }
        }
        if (g_mouseXInt > 0x112 && g_mouseYInt > 0xb1 && g_mouseXInt < 0x132 && g_mouseYInt < 0xc1) {
            DrawSmallPanel(0x112, 0xb1, 4, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x119, 0xb7, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x112, 0xb1, 4, 2, 3);
            DrawText("DONE", g_smallFont, g_drawSurface, 0x119, 0xb7, 0, 0);
            ShowSurface(g_drawSurface);
            if (g_player.routePoints[2].mapX == -1)
                ResetRoute();
            LoadLbm("chart1.lbm", g_sceneImage, 0);
            CopySurface(g_sceneImage, g_drawSurface);
            g_seaViewX = viewX;
            g_seaViewY = viewY;
            if (-1 < g_selectedPort)
                ShowPortInfoAt(g_portInfos[g_selectedPort].mapX, g_portInfos[g_selectedPort].mapY);
            DrawSeaMapView(g_seaViewX, g_seaViewY);
            return;
        }
    }
}

/* FUNCTION: HST 0x0002BC3A */
void DrawSeaButtons(void)
{
    DrawSmallPanel(0xca, 0xb1, 4, 2, 3);
    DrawText("WORLD", g_smallFont, g_drawSurface, 0xd0, 0xb7, 0, 0);
    DrawSmallPanel(0xea, 0xb1, 4, 2, 3);
    DrawText("COURSE", g_smallFont, g_drawSurface, 0xef, 0xb7, 0, 0);
    DrawSmallPanel(0x10a, 0xb1, 3, 2, 3);
    DrawText("LIST", g_smallFont, g_drawSurface, 0x110, 0xb7, 0, 0);
    DrawSmallPanel(0x122, 0xb1, 3, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x127, 0xb7, 0, 0);
}
