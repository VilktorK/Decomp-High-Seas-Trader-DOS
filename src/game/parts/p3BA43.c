/* Part p3BA43 of the area game (unit u10B8B): the tavern's bartender menu (RunBartenderMenu, 0x3C0B7), its
 * drawing (DrawBartenderMenu, 0x3BFB8) and the crew entertainment that the captain buys there
 * (BuyCrewEntertainment, 0x3BA43). The original is the code at 0x3BA43 to 0x3C4F0.
 */
#include <conio.h>
#include <i86.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0003BA43 */
void BuyCrewEntertainment(int portIndex, int personIndex)
{
    int cost;
    char numberText[20];
    char costText[52];

    CopySurface(g_sceneImage, g_drawSurface);
    DrawTavernScene(personIndex);
    if (g_homeGoldTierUnk > -1)
        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
    DrawPanel(0x3c, 0x3c, 12, 4, 1);
    cost = ((g_ports[portIndex].sizeLevelUnk + 1) / 3.0 + 2.0) * (g_player.apprenticeCount + (g_player.sailorCount + g_player.soldierCount));
    DrawText("Entertaining the crew will", g_messageArea, g_drawSurface, 0x46, 0x46, 0, 0);
    itoa(cost, numberText, 10);
    sprintf(costText, "%s %d%s", "cost", cost, " gold. Accept?");
    DrawText(costText, g_messageArea, g_drawSurface, 0x46, 0x50, 0, 0);
    DrawSmallPanel(0x69, 0x62, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x78, 0x68, 0, 0);
    DrawSmallPanel(0x9b, 0x62, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xad, 0x68, 0, 0);
    ShowSurface(g_drawSurface);
    PlayDigiClip("d04.raw", -1);
    g_buttonHeld = 1;
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit() != 0)
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x9b && g_mouseYInt > 0x62 && g_mouseXInt < 0xcb && g_mouseYInt < 0x72 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x9b, 0x62, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x78, 0x68, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                CopySurface(g_sceneImage, g_drawSurface);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                return;
            }
            if (g_mouseXInt > 0x69 && g_mouseYInt > 0x62 && g_mouseXInt < 0x99 && g_mouseYInt < 0x72 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x69, 0x62, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xad, 0x68, 0, 0);
                if (g_player.gold < cost) {
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawTavernScene(personIndex);
                    if (g_homeGoldTierUnk > -1)
                        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("Sorry captain, you haven't the funds.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    PlayDigiClip("d08.raw", -1);
                    WaitForDoneButton(0x88, 0x14);
                    return;
                } else {
                    g_tavernStepUnk++;
                    g_ledgers[0].expense5Unk += cost;
                    PlaySoundEffect(0x12);
                    g_player.gold -= cost;
                    g_player.morale += RandomBelow(0x15) + 10 + g_ports[portIndex].sizeLevelUnk * 2;
                    if (g_player.morale > 100)
                        g_player.morale = 100;
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawTavernScene(personIndex);
                    if (g_homeGoldTierUnk > -1)
                        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                    DrawPanel(0, 0, 20, 4, 1);
                    DrawText("The crew disperse into the streets of the port,", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    DrawText("singing the praises of their generous captain.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                    PlayDigiClip("d09.raw", -1);
                    WaitForDoneButton(0x88, 0x23);
                    return;
                }
            }
            g_buttonHeld = 1;
        }
    }
}

/* FUNCTION: HST 0x0003BFB8 */
void DrawBartenderMenu(void)
{
    DrawPanel(0x32, 0x32, 12, 5, 1);
    DrawText("What'll it be, captain?", g_messageArea, g_drawSurface, 0x3c, 0x3c, 0, 0);
    DrawSmallPanel(0x71, 0x49, 8, 2, 3);
    DrawText("GOSSIP", g_smallFont, g_drawSurface, 0x77, 0x4f, 0, 0);
    DrawSmallPanel(0x71, 0x59, 8, 2, 3);
    DrawText("SPEND MONEY", g_smallFont, g_drawSurface, 0x77, 0x5f, 0, 0);
    DrawSmallPanel(0x71, 0x69, 8, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x77, 0x6f, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003C0B7 */
void RunBartenderMenu(int portIndex, int personIndex)
{
    DrawBartenderMenu();
    PlayDigiClip("d05.raw", -1);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit() != 0)
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0) {
            if (g_mouseXInt > 0x71 && g_mouseYInt > 0x49 && g_mouseXInt < 0xb1 && g_mouseYInt < 0x59 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x71, 0x49, 8, 2, 4);
                DrawTextInColor(0x2c, "GOSSIP", g_smallFont, g_drawSurface, 0x77, 0x4f, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                ShowGossipScreen(portIndex, personIndex);
                CopySurface(g_sceneImage, g_drawSurface);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                DrawBartenderMenu();
            } else if (g_mouseXInt > 0x71 && g_mouseYInt > 0x59 && g_mouseXInt < 0xb1 && g_mouseYInt < 0x69 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x71, 0x59, 8, 2, 4);
                DrawTextInColor(0x2c, "SPEND MONEY", g_smallFont, g_drawSurface, 0x77, 0x5f, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_tavernStepUnk + 1 > 2) {
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawTavernScene(personIndex);
                    if (g_homeGoldTierUnk > -1)
                        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("I think your men have had enough, captain.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    PlayDigiClip("d06.raw", -1);
                    WaitForDoneButton(0x88, 0x14);
                } else if (g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount > 0) {
                    BuyCrewEntertainment(portIndex, personIndex);
                } else {
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawTavernScene(personIndex);
                    if (g_homeGoldTierUnk > -1)
                        CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                    DrawPanel(0, 0, 20, 3, 1);
                    DrawText("But, captain, you haven't got a crew.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                    PlayDigiClip("d07.raw", -1);
                    WaitForDoneButton(0x88, 0x14);
                }
                CopySurface(g_sceneImage, g_drawSurface);
                DrawTavernScene(personIndex);
                if (g_homeGoldTierUnk > -1)
                    CopySurfaceRectTransparent(g_personImage4Unk, 0x62, 2, 100, 100, g_drawSurface, 0x7d, 0x4e);
                DrawBartenderMenu();
            } else if (g_mouseXInt > 0x71 && g_mouseYInt > 0x69 && g_mouseXInt < 0xb1 && g_mouseYInt < 0x79 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x71, 0x69, 8, 2, 4);
                DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x77, 0x6f, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                return;
            } else {
                g_buttonHeld = 1;
            }
        }
    }
}
