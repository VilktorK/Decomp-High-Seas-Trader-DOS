#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x000249C1 */
/* Old-style definition: the callers pass ints, and the function keeps the state as a char. */
void DrawCaptainDialog(dialogState, shipIndex, slotsUsedUnk)
char dialogState;
int shipIndex;
int slotsUsedUnk;
{
    char text[60];

    if (dialogState == 0) {
        DrawPanel(0, 0, 20, 5, 1);
        if (GetNationRelation(g_player.nation, g_ships[shipIndex].nation) == 2) {
            DrawText("The captain welcomes you aboard.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            PlayDigiClip("p02.raw", g_ships[shipIndex].nation);
        } else {
            DrawText("The captain welcomes you aboard with a", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            DrawText("bottle of rum in his outstretched hand.", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
            PlayDigiClip("p01.raw", g_ships[shipIndex].nation);
        }
        DrawSmallPanel(0x3e, 0x30, 8, 2, 3);
        DrawText("REQUEST SUPP.", g_smallFont, g_drawSurface, 0x44, 0x36, NULL, 0);
        DrawSmallPanel(0x7e, 0x30, 8, 2, 3);
        DrawText("UPDATE CHARTS", g_smallFont, g_drawSurface, 0x84, 0x36, NULL, 0);
        DrawSmallPanel(0xbe, 0x30, 8, 2, 3);
        DrawText("SAIL AWAY", g_smallFont, g_drawSurface, 0xc4, 0x36, NULL, 0);
    } else if (dialogState == 2) {
        DrawPanel(0, 0, 20, 5, 1);
        sprintf(text, "%s %s %s", "I have a chart for", g_charts[g_ships[shipIndex].chartIndex].name, "that looks");
        DrawText(text, g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        DrawText("more up-to-date than yours. Interested?", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
        sprintf(text, "%s%d", "COST:", g_ships[shipIndex].chartCost);
        DrawText(text, g_messageArea, g_drawSurface, 100, 35, NULL, 0);
        DrawSmallPanel(0x6e, 0x32, 6, 2, 3);
        DrawText("YES", g_smallFont, g_drawSurface, 0x74, 0x38, NULL, 0);
        DrawSmallPanel(0x9e, 0x32, 6, 2, 3);
        DrawText("NO", g_smallFont, g_drawSurface, 0xa4, 0x38, NULL, 0);
        PlayDigiClip("p03.raw", g_ships[shipIndex].nation);
    } else if (dialogState == 3) {
        DrawPanel(0, 0, 20, 3, 1);
        DrawText("Sorry matey, I've got nothing to offer.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        PlayDigiClip("p04.raw", g_ships[shipIndex].nation);
        WaitForDoneButton(0x82, 0x19);
        CloseSoundStream();
    } else if (dialogState == 4) {
        DrawPanel(0, 0, 20, 3, 1);
        DrawText("Sorry captain, you haven't the funds!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        PlayDigiClip("pv03.raw", g_player.nation);
        WaitForDoneButton(0x82, 0x19);
        CloseSoundStream();
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00024D80 */
void RunCaptainDialog(int shipIndex)
{
    char slotsUsed;
    char slot;
    char dialogState;
    char chartState;
    char i;

    dialogState = 0;
    slotsUsed = 0;
    FadeOutPalette(0);
    for (slot = 0; slot < 8; slot++) {
        if (g_ships[shipIndex].slotUnk[slot] != -1)
            slotsUsed++;
    }
    DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
    FadeInPalette(g_palette, 0);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld != 0 && dialogState == 0) {
            if (g_mouseXInt > 0x3e && g_mouseYInt > 0x30 && g_mouseXInt < 0x7e && g_mouseYInt < 0x40) {
                CopySurface(g_drawSurface, g_telescopeImage);
                DrawSmallPanel(0x3e, 0x30, 8, 2, 4);
                DrawTextInColor(0x2c, "REQUEST SUPP.", g_smallFont, g_drawSurface, 0x44, 0x36, NULL, 0);
                ShowSurface(g_drawSurface);
                RunRequestSuppliesScreen(shipIndex);
                UpdateRateTotalsUnk();
                CopySurface(g_telescopeImage, g_drawSurface);
                dialogState = 0;
                DrawCaptainDialog(0, shipIndex, slotsUsed);
            }
            if (g_mouseXInt > 0x7e && g_mouseYInt > 0x30 && g_mouseXInt < 0xbe && g_mouseYInt < 0x40) {
                DrawSmallPanel(0x7e, 0x30, 8, 2, 4);
                DrawTextInColor(0x2c, "UPDATE CHARTS", g_smallFont, g_drawSurface, 0x84, 0x36, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
                chartState = 0;
                if (g_ships[shipIndex].chartIndex > -1) {
                    if (g_player.chartLevel[g_ships[shipIndex].chartIndex] == 0)
                        chartState = 1;
                    else if (g_player.chartLevel[g_ships[shipIndex].chartIndex] > 0 &&
                        g_player.chartLevel[g_ships[shipIndex].chartIndex] < g_gameYear)
                        chartState = 2;
                }
                dialogState = (chartState == 0) + 2;
                DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
                if (dialogState == 3) {
                    dialogState = 0;
                    DrawCaptainDialog(0, shipIndex, slotsUsed);
                }
            }
            if (g_mouseXInt > 0xbe && g_mouseYInt > 0x30 && g_mouseXInt < 0xee && g_mouseYInt < 0x40)
                break;
        } else if (g_mouseLeftHeld != 0 && dialogState == 2) {
            if (g_mouseXInt > 0x9e && g_mouseYInt > 0x32 && g_mouseXInt < 0xce && g_mouseYInt < 0x42) {
                DrawSmallPanel(0x9e, 0x32, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa4, 0x38, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
                dialogState = 0;
                DrawCaptainDialog(0, shipIndex, slotsUsed);
            }
            if (g_mouseXInt > 0x6e && g_mouseYInt > 0x32 && g_mouseXInt < 0x9e && g_mouseYInt < 0x42) {
                DrawSmallPanel(0x6e, 0x32, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x74, 0x38, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
                if (g_ships[shipIndex].chartCost > g_player.gold) {
                    DrawCaptainDialog(4, shipIndex, slotsUsed);
                } else {
                    /* slot is 8 here, not the chart: a bug of the original. */
                    g_player.chartLevel[slot] = g_ships[shipIndex].chartIndex;
                    g_player.chartAge[slot] = 0;
                    g_ledgers[0].expense1Unk += g_ships[shipIndex].chartCost;
                    g_player.gold -= g_ships[shipIndex].chartCost;
                    g_ships[shipIndex].chartIndex = -1;
                    for (i = 0; i < 100; i++) {
                        if (g_chartMarkers[i].chartIndex != -1 &&
                            g_chartMarkers[i].mapX > g_charts[slot].minX &&
                                g_chartMarkers[i].mapY > g_charts[slot].minY &&
                                    g_chartMarkers[i].mapX < g_charts[slot].maxX &&
                                        g_chartMarkers[i].mapY < g_charts[slot].maxY) {
                            g_chartMarkers[i].chartIndex = -1;
                            g_chartMarkers[i].mapX = -1;
                            g_chartMarkers[i].mapY = -1;
                        }
                    }
                    PlaceChartMarkers(slot);
                }
                dialogState = 0;
                DrawCaptainDialog(0, shipIndex, slotsUsed);
            }
        }
        HW_IDLE();
    }
    DrawSmallPanel(0xbe, 0x30, 8, 2, 4);
    DrawTextInColor(0x2c, "SAIL AWAY", g_smallFont, g_drawSurface, 0xc4, 0x36, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawCaptainDialog(dialogState, shipIndex, slotsUsed);
}

/* FUNCTION: HST 0x00025346 */
void HailShip(int shipIndex)
{
    DrawPanel(0, 0, 20, 2, 1);
    DrawText("Hail ship?", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("Yes", g_messageArea, g_drawSurface, 0x76, 10, NULL, 0);
    DrawText("No", g_messageArea, g_drawSurface, 0x9e, 10, NULL, 0);
    DrawSmallPanel(0x5c, 4, 3, 3, 3);
    DrawSmallPanel(0xb3, 4, 3, 3, 3);
    ShowSurface(g_drawSurface);
    PlayDigiClip("pv04.raw", g_player.nation);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x5c && g_mouseYInt > 4 && g_mouseXInt < 0x74 && g_mouseYInt < 0x1c) {
                DrawSmallPanel(0x5c, 4, 3, 3, 4);
                ShowSurface(g_drawSurface);
                delay(50);
                RunCaptainDialog(shipIndex);
                UpdateSeaFrame();
                LoadShipClassImageUnk();
                DrawHeadingIndicatorUnk(2);
                StepViewSprite(2);
                DrawWindLevelSprite();
                DrawPlayerShipStatus();
                ShowSurface(g_drawSurface);
                return;
            }
            if (g_mouseXInt > 0xb3 && g_mouseYInt > 4 && g_mouseXInt < 0xcb && g_mouseYInt < 0x1c)
                return;
        }
        HW_IDLE();
    }
}
