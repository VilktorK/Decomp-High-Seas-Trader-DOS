/* Part p4315A of the area game: the outfit screen of a port (RunOutfitScreen). The original is the code at 0x4315A
 * to 0x44403 (exclusive). The screen works on copies of the ship's hull, sail, mast and cannon state: it copies them
 * from the ship at entry, and writes them back on REPAIR.
 */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x0004315A */
void RunOutfitScreen(int portIndex, int unusedUnk)
{
    int i;
    HwFloat factor;
    int cost;
    int amount;
    int item;
    int total;

    amount = 0;
    cost = 0;
    g_outfitPriceUnk = -1;
    FadeOutPalette(0);
    LoadLbm("outfit.lbm", g_sceneImage, 0);
    LoadPaletteFile(g_palette, "outfit.pal");
    LoadLbm("rep_key1.lbm", g_panelImageUnk, 0);
    if (g_shipPicture0 != 0)
        free(g_shipPicture0);
    if (g_shipPicture1 != 0)
        free(g_shipPicture1);
    if (g_shipPicture2 != 0)
        free(g_shipPicture2);
    g_shipPicture0 = LoadPartialLbm("outfit1.lbm", 130, 0);
    g_shipPicture1 = LoadPartialLbm("outfit2.lbm", 130, 0);
    g_shipPicture2 = LoadPartialLbm("outfit3.lbm", 130, 0);
    g_boardImage = LoadPartialLbm("outfit4.lbm", 130, 0);
    free(g_meterSpritesUnk);
    free(g_damageSpritesUnk);
    g_meterSpritesUnk = CreateSpriteList(10, g_shipPicture0, 0, 60, 46, 1, 0, 0);
    g_damageSpritesUnk = CreateSpriteList(10, g_shipPicture1, 0, 60, 46, 1, 0, 0);
    g_meterSpritesLarge3Unk = CreateSpriteList(10, g_shipPicture2, 0, 60, 46, 1, 0, 0);
    g_meterSpritesLarge4Unk = CreateSpriteList(10, g_boardImage, 0, 60, 46, 1, 0, 0);
    g_meterSpritesSmall1Unk = CreateSpriteList(8, g_shipPicture0, 92, 26, 37, 1, 0, 0);
    g_meterSpritesSmall2Unk = CreateSpriteList(8, g_shipPicture1, 92, 26, 37, 1, 0, 0);
    g_meterSpritesSmall3Unk = CreateSpriteList(8, g_shipPicture2, 92, 26, 37, 1, 0, 0);
    g_meterSpritesSmall4Unk = CreateSpriteList(8, g_boardImage, 92, 26, 37, 1, 0, 0);
    for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
        g_outfit.upperHull[g_mouseXInt] = g_player.upperHullDamage[g_mouseXInt];
    for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
        g_outfit.lowerHull[g_mouseXInt] = g_player.lowerHullDamage[g_mouseXInt];
    for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
        g_outfit.sails[g_mouseXInt] = g_player.stormDamage[g_mouseXInt];
    for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
        g_outfit.masts[g_mouseXInt] = g_player.mastDamage[g_mouseXInt];
    for (g_mouseXInt = 0; g_mouseXInt < 8; g_mouseXInt++)
        g_outfit.cannon[g_mouseXInt] = g_player.cannonOrdersUnk[g_mouseXInt];
    g_outfitItem = -1;
    g_outfitValueUnk = -1;
    CopySurface(g_sceneImage, g_drawSurface);
    DrawOutfitScreen(portIndex, amount);
    DrawShipClassPanel(-1);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseXInt > 160 && g_outfitItem == -1) {
            WaitForOutfitClick(1);
            if (g_outfitItem > 24 && g_outfitItem < 33) {
                g_buttonHeld = 1;
                RunBatteryCannonMenu(portIndex, g_outfitItem - 25);
                g_outfitItem = -1;
                CopySurface(g_sceneImage, g_drawSurface);
                DrawOutfitScreen(portIndex, amount);
                DrawShipClassPanel(-1);
                ShowSurface(g_drawSurface);
            } else {
                amount = 0;
                DrawOutfitScreen(portIndex, amount);
            }
        }
        if (g_mouseLeftHeld != 0 && g_mouseXInt < 160) {
            if (g_mouseXInt > 131 && g_mouseYInt > 58 && g_mouseXInt < 163 && g_mouseYInt < 74 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(128, 60, 4, 2, 4);
                DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 137, 66, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(128, 60, 4, 2, 3);
                DrawText("DONE", g_smallFont, g_drawSurface, 137, 66, 0, 0);
                FadeOutPalette(0);
                DrawShipPanel();
                CloseAnimStream();
                LoadPortScene(portIndex);
                ReloadShipScreenGraphics();
                FadeInPalette(g_palette, 0);
                g_leaveOutfit = 1;
                return;
            }
            if (g_mouseXInt > 64 && g_mouseYInt > 58 && g_mouseXInt < 128 && g_mouseYInt < 74 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(64, 60, 8, 2, 4);
                DrawTextInColor(0x2c, "SUPPLIES", g_smallFont, g_drawSurface, 82, 66, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                FadeOutPalette(0);
                ReloadShipScreenGraphics();
                DrawShipPanel();
                CloseAnimStream();
                LoadPortScene(portIndex);
                ShowSurface(g_drawSurface);
                FadeInPalette(g_palette, 0);
                return;
            }
            if (g_mouseXInt > 0 && g_mouseYInt > 60 && g_mouseXInt < 64 && g_mouseYInt < 76 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(0, 60, 8, 2, 4);
                DrawTextInColor(0x2c, "CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 66, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0, 60, 8, 2, 3);
                DrawText("CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 66, 0, 0);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 52 && g_mouseYInt > 160 && g_mouseXInt < 116 && g_mouseYInt < 176 &&
                g_outfitItem == -1 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                total = 0;
                for (i = 0; i < 12; i++) {
                    if (g_player.upperHullQualityUnk[i] < g_ports[portIndex].repairQuality)
                        total++;
                    if (g_player.lowerHullQualityUnk[i] < g_ports[portIndex].repairQuality)
                        total++;
                }
                for (i = 0; i < 3; i++) {
                    if (g_player.componentQualityUnk[i] < g_ports[portIndex].repairQuality)
                        total++;
                }
                if (total > 0) {
                    DrawSmallPanel(52, 160, 8, 2, 4);
                    DrawText("UPGRADE ALL", g_smallFont, g_drawSurface, 59, 166, 0, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawSmallPanel(53, 160, 8, 2, 3);
                    DrawText("UPGRADE ALL", g_smallFont, g_drawSurface, 59, 166, 0, 0);
                    ShowSurface(g_drawSurface);
                    UpgradeAllAtPort(portIndex);
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawOutfitScreen(portIndex, amount);
                    DrawShipClassPanel(-1);
                    ShowSurface(g_drawSurface);
                }
            } else if (g_mouseXInt > 52 && g_mouseYInt > 176 && g_mouseXInt < 116 && g_mouseYInt < 192 &&
                g_outfitItem == -1 && g_buttonHeld == 0) {
                g_buttonHeld = 1;
                total = 0;
                for (i = 0; i < 12; i++)
                    total = total + g_player.upperHullDamage[i] + g_player.lowerHullDamage[i];
                for (i = 0; i < 3; i++)
                    total = total + g_player.stormDamage[i] + g_player.mastDamage[i];
                if (total > 0) {
                    DrawSmallPanel(52, 176, 8, 2, 4);
                    DrawText("REPAIR ALL", g_smallFont, g_drawSurface, 59, 182, 0, 0);
                    ShowSurface(g_drawSurface);
                    delay(50);
                    DrawSmallPanel(53, 176, 8, 2, 3);
                    DrawText("REPAIR ALL", g_smallFont, g_drawSurface, 59, 182, 0, 0);
                    ShowSurface(g_drawSurface);
                    RepairAllAtPort(portIndex);
                    for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                        g_outfit.upperHull[g_mouseXInt] = g_player.upperHullDamage[g_mouseXInt];
                    for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                        g_outfit.lowerHull[g_mouseXInt] = g_player.lowerHullDamage[g_mouseXInt];
                    for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                        g_outfit.sails[g_mouseXInt] = g_player.stormDamage[g_mouseXInt];
                    for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                        g_outfit.masts[g_mouseXInt] = g_player.mastDamage[g_mouseXInt];
                    amount = 0;
                    g_outfitItem = -1;
                    g_outfitValueUnk = -1;
                    CopySurface(g_sceneImage, g_drawSurface);
                    DrawOutfitScreen(portIndex, amount);
                    DrawShipClassPanel(-1);
                    ShowSurface(g_drawSurface);
                }
            }
        }
        if (g_mouseLeftHeld != 0 && g_outfitItem != -1) {
            if (g_mouseXInt > 105 && g_mouseYInt > 130 && g_mouseXInt < 121 && g_mouseYInt < 146) {
                DrawSmallPanel(105, 130, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 111, 136, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (amount > 0) {
                    amount--;
                    g_outfitValueUnk++;
                }
                DrawOutfitScreen(portIndex, amount);
                delay(g_delayTable[DELAY_OUTFIT]);
            } else if (g_mouseXInt > 122 && g_mouseYInt > 130 && g_mouseXInt < 138 && g_mouseYInt < 146) {
                DrawSmallPanel(122, 130, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 128, 136, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                factor = (g_ports[portIndex].sizeLevelUnk * 0.02 + 1.0) *
                    g_shipClasses[g_player.shipType].repairPriceUnk;
                HW_STORED(factor);
                if (g_outfitItem < 13)
                    cost = 2;
                else if (g_outfitItem < 25)
                    cost = 2;
                else if (g_outfitItem < 33)
                    cost = 0;
                else if (g_outfitItem < 36)
                    cost = 1;
                else if (g_outfitItem < 39)
                    cost = 3;
                factor = cost * factor;
                HW_STORED(factor);
                factor = amount * factor;
                cost = factor;
                if (amount < g_sectionValueUnk && g_player.gold >= cost) {
                    amount++;
                    g_outfitValueUnk--;
                }
                DrawOutfitScreen(portIndex, amount);
                delay(g_delayTable[DELAY_OUTFIT]);
            } else if (g_mouseXInt > 56 && g_mouseYInt > 174 && g_mouseXInt < 103 && g_mouseYInt < 190 &&
                g_buttonHeld == 0) {
                int expense;
                g_buttonHeld = 1;
                DrawSmallPanel(56, 174, 6, 2, 4);
                DrawTextInColor(0x2c, "UPGRADE", g_smallFont, g_drawSurface, 62, 180, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_outfitPriceUnk != -1 && g_outfitPriceUnk <= g_player.gold) {
                    expense = g_ledgers[0].expense4Unk + g_outfitPriceUnk;
                    if (g_outfitItem < 13) {
                        if (g_player.upperHullQualityUnk[g_outfitItem] < g_ports[portIndex].repairQuality) {
                            g_player.upperHullQualityUnk[g_outfitItem] = g_ports[portIndex].repairQuality;
                            g_player.gold -= g_outfitPriceUnk;
                            g_ledgers[0].expense4Unk = expense;
                        }
                    } else if (g_outfitItem < 25) {
                        if (g_player.upperHullQualityUnk[g_outfitItem] < g_ports[portIndex].repairQuality) {
                            g_player.upperHullQualityUnk[g_outfitItem] = g_ports[portIndex].repairQuality;
                            g_player.gold -= g_outfitPriceUnk;
                            g_ledgers[0].expense4Unk = expense;
                        }
                    } else if (g_outfitItem > 35 && g_outfitItem < 39) {
                        if (g_player.componentQualityUnk[g_outfitItem - 36] < g_ports[portIndex].repairQuality) {
                            g_player.componentQualityUnk[g_outfitItem - 36] = g_ports[portIndex].repairQuality;
                            g_player.gold -= g_outfitPriceUnk;
                            g_ledgers[0].expense4Unk = expense;
                        }
                    }
                }
                g_outfitItem = -1;
                g_outfitValueUnk = -1;
                CopySurface(g_sceneImage, g_drawSurface);
                DrawOutfitScreen(portIndex, amount);
                DrawShipClassPanel(-1);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 104 && g_mouseYInt > 174 && g_mouseXInt < 151 && g_mouseYInt < 190 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(104, 174, 6, 2, 4);
                DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 110, 180, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                    g_outfit.upperHull[g_mouseXInt] = g_player.upperHullDamage[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                    g_outfit.lowerHull[g_mouseXInt] = g_player.lowerHullDamage[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                    g_outfit.sails[g_mouseXInt] = g_player.stormDamage[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                    g_outfit.masts[g_mouseXInt] = g_player.mastDamage[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 8; g_mouseXInt++)
                    g_outfit.cannon[g_mouseXInt] = g_player.cannonOrdersUnk[g_mouseXInt];
                g_outfitItem = -1;
                g_outfitValueUnk = -1;
                CopySurface(g_sceneImage, g_drawSurface);
                DrawOutfitScreen(portIndex, amount);
                DrawShipClassPanel(-1);
                ShowSurface(g_drawSurface);
            } else if (g_mouseXInt > 8 && g_mouseYInt > 174 && g_mouseXInt < 55 && g_mouseYInt < 190 &&
                g_buttonHeld == 0) {
                g_buttonHeld = 1;
                DrawSmallPanel(8, 174, 6, 2, 4);
                DrawTextInColor(0x2c, "REPAIR", g_smallFont, g_drawSurface, 14, 180, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                g_ledgers[0].expense4Unk += cost;
                g_player.gold -= cost;
                cost = 0;
                item = g_outfitItem;
                if (item > 0 && item < 13) {
                    PlaySoundEffect(0x18);
                    g_outfit.upperHull[item - 1] = g_outfitValueUnk;
                    if (g_player.upperHullQualityUnk[item - 1] > g_ports[portIndex].repairQuality)
                        g_player.upperHullQualityUnk[item - 1] = g_ports[portIndex].repairQuality;
                }
                if (item > 12 && item < 25) {
                    PlaySoundEffect(0x18);
                    g_outfit.lowerHull[item - 13] = g_outfitValueUnk;
                    if (g_player.lowerHullQualityUnk[item - 13] > g_ports[portIndex].repairQuality)
                        g_player.lowerHullQualityUnk[item - 13] = g_ports[portIndex].repairQuality;
                }
                if (item > 24 && item < 33)
                    g_outfit.cannon[item - 25] = g_outfitValueUnk;
                if (item > 32 && item < 36) {
                    PlaySoundEffect(0x1b);
                    g_outfit.sails[item - 33] = g_outfitValueUnk;
                }
                if (item > 35 && item < 39) {
                    g_outfit.masts[item - 36] = g_outfitValueUnk;
                    if (g_player.componentQualityUnk[item - 36] > g_ports[portIndex].repairQuality)
                        g_player.componentQualityUnk[item - 36] = g_ports[portIndex].repairQuality;
                }
                for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                    g_player.upperHullDamage[g_mouseXInt] = g_outfit.upperHull[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 12; g_mouseXInt++)
                    g_player.lowerHullDamage[g_mouseXInt] = g_outfit.lowerHull[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                    g_player.stormDamage[g_mouseXInt] = g_outfit.sails[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 3; g_mouseXInt++)
                    g_player.mastDamage[g_mouseXInt] = g_outfit.masts[g_mouseXInt];
                for (g_mouseXInt = 0; g_mouseXInt < 8; g_mouseXInt++)
                    g_player.cannonOrdersUnk[g_mouseXInt] = g_outfit.cannon[g_mouseXInt];
                amount = 0;
                g_outfitItem = -1;
                g_outfitValueUnk = -1;
                CopySurface(g_sceneImage, g_drawSurface);
                DrawOutfitScreen(portIndex, amount);
                DrawShipClassPanel(-1);
                ShowSurface(g_drawSurface);
            }
        }
    }
}
