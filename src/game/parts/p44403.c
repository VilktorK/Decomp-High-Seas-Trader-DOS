/* Part p44403 of the area game (unit u10B8B): the repair screen. DrawRepairPanel draws it from the working copies
 * of the outfit and the planks and sailcloth supplies, and RunRepairScreen runs it until the player repairs, picks
 * another component or leaves through CANCEL. The original is the code at 0x44403 to 0x45220.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00044403 */
void DrawRepairPanel(int sailFlagUnk, int repairs)
{
    char text[52];

    CopySurface(g_sceneImage, g_drawSurface);
    DrawShipClassPanel(-1);
    DrawPanel(0, 0, 10, 4, 1);
    DrawPanel(0, 0x49, 10, 8, 1);
    sprintf(text, "%s %s", "Repairs:", "Poor");
    DrawText(text, g_messageArea, g_drawSurface, 8, 8, NULL, 0);
    DrawText("Planks", g_messageArea, g_drawSurface, 0x12, 0x1b, NULL, 0);
    DrawText("Sailcloth", g_messageArea, g_drawSurface, 0x55, 0x1b, NULL, 0);
    sprintf(text, "%d", g_player.planks);
    DrawText(text, g_messageArea, g_drawSurface, 0x1c, 0x27, NULL, 0);
    sprintf(text, "%d", g_player.sailcloth);
    DrawText(text, g_messageArea, g_drawSurface, 0x5e, 0x27, NULL, 0);
    if (g_outfitItem == -1) {
        DrawShipClassPanel(-1);
        DrawText("Select a component to", g_messageArea, g_drawSurface, 10, 0x53, NULL, 0);
        DrawText("repair.", g_messageArea, g_drawSurface, 10, 0x5d, NULL, 0);
        DrawSmallPanel(0x27, 0xb2, 10, 2, 3);
        DrawText("CANCEL", g_smallFont, g_drawSurface, 0x2d, 0xb8, NULL, 0);
    } else {
        if (g_outfitItem < 13)
            strcpy(text, "Upper hull");
        else if (g_outfitItem < 25)
            strcpy(text, "Lower hull");
        else if (g_outfitItem < 36)
            strcpy(text, "Sail");
        else if (g_outfitItem < 39)
            strcpy(text, "Mast");
        DrawText(text, g_messageArea, g_drawSurface, 0x2d, 0x55, NULL, 0);
        sprintf(text, "%s %d", "Damage:", g_sectionValueUnk);
        strcat(text, "%");
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0x79, NULL, 0);
        sprintf(text, "%s %d", "Repairs:", repairs);
        strcat(text, "%");
        DrawText(text, g_messageArea, g_drawSurface, 0x10, 0x86, NULL, 0);
        DrawSmallPanel(0x69, 0x82, 2, 2, 3);
        DrawText("<", g_smallFont, g_drawSurface, 0x6f, 0x88, NULL, 0);
        DrawSmallPanel(0x7a, 0x82, 2, 2, 3);
        DrawText(">", g_smallFont, g_drawSurface, 0x80, 0x88, NULL, 0);
        DrawSmallPanel(0x20, 0xae, 6, 2, 3);
        DrawText("REPAIR", g_smallFont, g_drawSurface, 0x26, 0xb4, NULL, 0);
        DrawSmallPanel(0x50, 0xae, 6, 2, 3);
        DrawText("CANCEL", g_smallFont, g_drawSurface, 0x56, 0xb4, NULL, 0);
        if (g_outfitItem > 0x23 && g_outfitItem < 0x27)
            g_outfitItem = -1;
    }
    ShowSurface(g_drawSurface);
}

/* The flag of the selected section is the top byte of the dword 3 bytes below it, read signed (0x44ADE:
 * mov eax, [esp-3]; sar eax, 24). The callers pass it to DrawRepairPanel in EAX. */

/* FUNCTION: HST 0x000447FA */
void RunRepairScreen(void)
{
    char sailFlagUnk;
    int repairs;
    int next;
    int item;

    repairs = 0;
    sailFlagUnk = 0;
    FadeOutPalette(0);
    LoadLbm("outfit.lbm", g_sceneImage, 0);
    LoadPaletteFile(g_palette, "outfit.pal");
    LoadLbm("rep_key1.lbm", g_panelImageUnk, 0);
    if (g_shipPicture0 != NULL)
        free(g_shipPicture0);
    if (g_shipPicture1 != NULL)
        free(g_shipPicture1);
    if (g_shipPicture2 != NULL)
        free(g_shipPicture2);
    g_shipPicture0 = LoadPartialLbm("outfit1.lbm", 0x82, 0);
    g_shipPicture1 = LoadPartialLbm("outfit2.lbm", 0x82, 0);
    g_shipPicture2 = LoadPartialLbm("outfit3.lbm", 0x82, 0);
    g_boardImage = LoadPartialLbm("outfit4.lbm", 0x82, 0);
    free(g_meterSpritesUnk);
    free(g_damageSpritesUnk);
    g_meterSpritesUnk = CreateSpriteList(10, g_shipPicture0, 0, 0x3c, 0x2e, 1, 0, 0);
    g_damageSpritesUnk = CreateSpriteList(10, g_shipPicture1, 0, 0x3c, 0x2e, 1, 0, 0);
    g_meterSpritesLarge3Unk = CreateSpriteList(10, g_shipPicture2, 0, 0x3c, 0x2e, 1, 0, 0);
    g_meterSpritesLarge4Unk = CreateSpriteList(10, g_boardImage, 0, 0x3c, 0x2e, 1, 0, 0);
    g_meterSpritesSmall1Unk = CreateSpriteList(8, g_shipPicture0, 0x5c, 0x1a, 0x25, 1, 0, 0);
    g_meterSpritesSmall2Unk = CreateSpriteList(8, g_shipPicture1, 0x5c, 0x1a, 0x25, 1, 0, 0);
    g_meterSpritesSmall3Unk = CreateSpriteList(8, g_shipPicture2, 0x5c, 0x1a, 0x25, 1, 0, 0);
    g_meterSpritesSmall4Unk = CreateSpriteList(8, g_boardImage, 0x5c, 0x1a, 0x25, 1, 0, 0);
    g_mouseXInt = 0;
    do {
        g_outfit.upperHull[g_mouseXInt] = g_player.upperHullDamage[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 12);
    g_mouseXInt = 0;
    do {
        g_outfit.lowerHull[g_mouseXInt] = g_player.lowerHullDamage[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 12);
    g_mouseXInt = 0;
    do {
        g_outfit.sails[g_mouseXInt] = g_player.stormDamage[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 3);
    g_mouseXInt = 0;
    do {
        g_outfit.masts[g_mouseXInt] = g_player.mastDamage[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 3);
    g_outfitItem = -1;
    g_outfitValueUnk = -1;
    CopySurface(g_sceneImage, g_drawSurface);
    DrawRepairPanel(sailFlagUnk, repairs);
    DrawShipClassPanel(-1);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseXInt > 0xa0 && g_outfitItem == -1) {
                WaitForOutfitClick(0);
                if (g_outfitItem > 0 && g_outfitItem < 0x19)
                    sailFlagUnk = 0;
                else if (g_outfitItem > 0x20 && g_outfitItem < 0x24)
                    sailFlagUnk = 1;
                DrawRepairPanel(sailFlagUnk, repairs);
            }
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            if (g_mouseLeftHeld != 0 && g_mouseXInt > 0x27 && g_mouseYInt > 0xb2 && g_mouseXInt < 0x77 &&
                g_mouseYInt < 0xc2 && g_outfitItem == -1 && g_buttonHeld == 0) {
                DrawSmallPanel(0x27, 0xb2, 10, 2, 4);
                DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0x2d, 0xb8, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x27, 0xb2, 10, 2, 3);
                DrawText("CANCEL", g_smallFont, g_drawSurface, 0x2d, 0xb8, NULL, 0);
                ShowSurface(g_drawSurface);
                FadeOutPalette(0);
                DrawShipPanel();
                LoadLbm("cabin.lbm", g_sceneImage, 0);
                LoadPaletteFile(g_palette, "cabin.pal");
                ReloadShipScreenGraphics();
                FadeInPalette(g_palette, 0);
                return;
            }
            if (g_mouseLeftHeld != 0 && g_mouseXInt < 0xa0 && g_mouseXInt > 0x50 && g_mouseYInt > 0xae &&
                g_mouseXInt < 0x80 && g_mouseYInt < 0xbe && g_outfitItem != -1 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0x50, 0xae, 6, 2, 4);
                DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0x56, 0xb4, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x80, 0x3c, 4, 2, 3);
                DrawText("CANCEL", g_smallFont, g_drawSurface, 0x89, 0x42, NULL, 0);
                g_outfitItem = -1;
                g_outfitValueUnk = -1;
                repairs = 0;
                CopySurface(g_sceneImage, g_drawSurface);
                DrawRepairPanel(sailFlagUnk, repairs);
                DrawShipClassPanel(-1);
                ShowSurface(g_drawSurface);
            }
            HW_IDLE();
        } while (g_mouseLeftHeld == 0 || g_outfitItem == -1);
        if (g_mouseXInt > 0x69 && g_mouseYInt > 0x82 && g_mouseXInt < 0x79 && g_mouseYInt < 0x92) {
            DrawSmallPanel(0x69, 0x82, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x6f, 0x88, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (repairs > 0)
                repairs = repairs - 1;
            DrawRepairPanel(sailFlagUnk, repairs);
            delay(g_delayTable[DELAY_REPAIR]);
        }
        if (g_mouseXInt > 0x7a && g_mouseYInt > 0x82 && g_mouseXInt < 0x8a && g_mouseYInt < 0x92) {
            DrawSmallPanel(0x7a, 0x82, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x80, 0x88, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            next = repairs + 1;
            if (sailFlagUnk != 0) {
                if (g_shipClasses[g_player.shipType].repairPriceUnk * next <= g_player.sailcloth && repairs < g_outfitValueUnk)
                    repairs = next;
            } else if (g_shipClasses[g_player.shipType].repairPriceUnk * next <= g_player.planks && repairs < g_outfitValueUnk)
                repairs = next;
            DrawRepairPanel(sailFlagUnk, repairs);
            delay(g_delayTable[DELAY_REPAIR]);
        }
        if (g_mouseXInt > 0x20 && g_mouseYInt > 0xae && g_mouseXInt < 0x50 && g_mouseYInt < 0xbe && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x20, 0xae, 6, 2, 4);
            DrawTextInColor(0x2c, "REPAIR", g_smallFont, g_drawSurface, 0x26, 0xb4, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (sailFlagUnk != 0)
                g_player.sailcloth = g_player.sailcloth - g_shipClasses[g_player.shipType].repairPriceUnk * repairs;
            else
                g_player.planks = g_player.planks - g_shipClasses[g_player.shipType].repairPriceUnk * repairs;
            item = g_outfitItem;
            if (item > 0 && item < 13) {
                PlaySoundEffect(0x18);
                g_outfit.upperHull[item - 1] = g_outfitValueUnk - repairs;
                g_player.upperHullQualityUnk[item - 1] = 0;
            }
            if (item > 12 && item < 25) {
                PlaySoundEffect(0x18);
                g_outfit.lowerHull[item - 13] = g_outfitValueUnk - repairs;
                g_player.lowerHullQualityUnk[item - 13] = 0;
            }
            if (item > 0x20 && item < 0x24) {
                PlaySoundEffect(0x1b);
                g_outfit.sails[item - 33] = g_outfitValueUnk - repairs;
            }
            g_mouseXInt = 0;
            do {
                g_player.upperHullDamage[g_mouseXInt] = g_outfit.upperHull[g_mouseXInt];
                g_mouseXInt = g_mouseXInt + 1;
            } while (g_mouseXInt < 12);
            g_mouseXInt = 0;
            do {
                g_player.lowerHullDamage[g_mouseXInt] = g_outfit.lowerHull[g_mouseXInt];
                g_mouseXInt = g_mouseXInt + 1;
            } while (g_mouseXInt < 12);
            g_mouseXInt = 0;
            do {
                g_player.stormDamage[g_mouseXInt] = g_outfit.sails[g_mouseXInt];
                g_mouseXInt = g_mouseXInt + 1;
            } while (g_mouseXInt < 3);
            g_outfitItem = -1;
            g_outfitValueUnk = -1;
            repairs = 0;
            CopySurface(g_sceneImage, g_drawSurface);
            DrawRepairPanel(sailFlagUnk, repairs);
            DrawShipClassPanel(-1);
            ShowSurface(g_drawSurface);
        }
    }
}
