/* Part p46D57 of the area game: the SUPPLIES screen of a port (RunSuppliesScreen). The original is the
 * code at 0x46D57 to 0x48650 (6393 bytes). The RATIONS page (Water, Meat, Fruit, Rum) and the MATERIALS
 * page (Sailcloth, Planks, Small arms, and the BUY box for ammunition) have a sell (-) and a buy (+) box per
 * row; the CANNON/REPAIR box runs RunOutfitScreen, the SUPPLIES box redraws the page, and DONE leaves.
 */
#include <conio.h>
#include <dos.h>
#include <math.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00046D57 */
void RunSuppliesScreen(int portIndex, int unusedUnk)
{
    int delayMs;
    char showMaterials;
    float cargoTons;
    float gold;
    float price;

    showMaterials = 0;
    gold = g_player.gold;
    cargoTons = g_player.cargoLoad;
    delayMs = (float)g_scrollDelay * 0.8;
    g_iconsImage = LoadPartialLbm("icons.lbm", 20, NULL);
    g_iconSprites = CreateSpriteList(8, g_iconsImage, 0, 20, 20, 1, 0, 0);
    price = g_ports[portIndex].sizeLevelUnk + 1;
    price = (price * 0.04 + 0.6) * g_priceScaleUnk;
    g_suppliesWater = g_player.water;
    g_suppliesMeat = g_player.meat;
    g_suppliesFruit = g_player.fruitStock;
    g_suppliesRum = g_player.rum;
    g_suppliesSailcloth = g_player.sailcloth;
    g_suppliesPlanks = g_player.planks;
    g_suppliesSmallArms = g_player.smallArms;
    g_buttonHeld = 0;
    CopySurface(g_panelImageUnk, g_drawSurface);
    AdvanceAnimFrame();
    DrawSuppliesScreen(portIndex, 0, gold, cargoTons);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_leaveOutfit == 1) {
            g_leaveOutfit = 0;
            free(g_iconsImage);
            free(g_iconSprites);
            g_player.water = g_suppliesWater;
            g_player.meat = g_suppliesMeat;
            g_player.fruitStock = g_suppliesFruit;
            g_player.rum = g_suppliesRum;
            UpdateRationLevels();
            g_player.sailcloth = g_suppliesSailcloth;
            g_player.planks = g_suppliesPlanks;
            g_player.smallArms = g_suppliesSmallArms;
            if (g_player.gold > (int)gold)
                g_ledgers[0].expense1Unk += labs(g_player.gold - (int)gold);
            else if (g_player.gold < (int)gold)
                g_ledgers[0].income10Unk += labs(g_player.gold - (int)gold);
            g_player.gold = gold;
            if (g_player.gold < 0)
                g_player.gold = 0;
            g_player.cargoLoad = cargoTons;
            break;
        }
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0 || g_buttonHeld != 0)
            continue;
        if (g_mouseXInt > 0x83 && g_mouseYInt > 0x3c && g_mouseXInt < 0xa3 && g_mouseYInt < 0x4c ||
            g_leaveOutfit == 1) {
            g_leaveOutfit = 1;
            DrawSmallPanel(0x80, 0x3c, 4, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x89, 0x42, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x80, 0x3c, 4, 2, 3);
            DrawText("DONE", g_smallFont, g_drawSurface, 0x89, 0x42, NULL, 0);
        }
        /* RATIONS page box. */
        if (g_mouseXInt > 0xb9 && g_mouseYInt > 0xb3 && g_mouseXInt < 0xf1 && g_mouseYInt < 0xc3) {
            DrawSmallPanel(0xb9, 0xb3, 7, 2, 4);
            DrawTextInColor(0x2c, "RATIONS", g_smallFont, g_drawSurface, 0xc9, 0xb9, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            CopySurface(g_panelImageUnk, g_drawSurface);
            AdvanceAnimFrame();
            DrawSuppliesScreen(portIndex, 0, gold, cargoTons);
            showMaterials = 0;
        }
        /* MATERIALS page box. */
        if (g_mouseXInt > 0xf1 && g_mouseYInt > 0xb3 && g_mouseXInt < 0x129 && g_mouseYInt < 0xc3) {
            DrawSmallPanel(0xf1, 0xb3, 7, 2, 4);
            DrawTextInColor(0x2c, "MATERIALS", g_smallFont, g_drawSurface, 0xfb, 0xb9, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            CopySurface(g_panelImageUnk, g_drawSurface);
            AdvanceAnimFrame();
            DrawSuppliesScreen(portIndex, 1, gold, cargoTons);
            showMaterials = 1;
        }
        /* CANNON/REPAIR box: the working counts go back to the ship, then the outfit screen runs. */
        if (g_mouseXInt > 0 && g_mouseYInt > 0x3a && g_mouseXInt < 0x40 && g_mouseYInt < 0x4a) {
            DrawSmallPanel(0, 0x3c, 8, 2, 4);
            DrawTextInColor(0x2c, "CANNON/REPAIR", g_smallFont, g_drawSurface, 6, 0x42, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            CopySurface(g_panelImageUnk, g_drawSurface);
            AdvanceAnimFrame();
            DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
            g_player.water = g_suppliesWater;
            g_player.meat = g_suppliesMeat;
            g_player.fruitStock = g_suppliesFruit;
            g_player.rum = g_suppliesRum;
            UpdateRationLevels();
            g_player.sailcloth = g_suppliesSailcloth;
            g_player.planks = g_suppliesPlanks;
            g_player.smallArms = g_suppliesSmallArms;
            if (g_player.gold > (int)gold)
                g_ledgers[0].expense1Unk += labs(g_player.gold - (int)gold);
            else if (g_player.gold < (int)gold)
                g_ledgers[0].income10Unk += labs(g_player.gold - (int)gold);
            g_player.gold = gold;
            if (g_player.gold < 0)
                g_player.gold = 0;
            g_player.cargoLoad = cargoTons;
            RunOutfitScreen(portIndex, 0);
            gold = g_player.gold;
            cargoTons = g_player.cargoLoad;
            if (g_leaveOutfit == 0) {
                CopySurface(g_panelImageUnk, g_drawSurface);
                AdvanceAnimFrame();
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
            }
        }
        /* SUPPLIES box: redraws the page. */
        if (g_mouseXInt > 0x40 && g_mouseYInt > 0x3a && g_mouseXInt < 0x80 && g_mouseYInt < 0x4a) {
            DrawSmallPanel(0x40, 0x3c, 8, 2, 4);
            DrawTextInColor(0x2c, "SUPPLIES", g_smallFont, g_drawSurface, 0x52, 0x42, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            CopySurface(g_panelImageUnk, g_drawSurface);
            AdvanceAnimFrame();
            DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
        }
        if (showMaterials == 0) {
            /* RATIONS: Water, Meat, Fruit and Rum, 500 units a click. */
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x56 && g_mouseXInt < 0x89 && g_mouseYInt < 0x66) {
                DrawSmallPanel(0x79, 0x56, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x5c, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesWater - 500 > -1) {
                    g_suppliesWater -= 500;
                    gold += ceil(price * 10.0);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x56 && g_mouseXInt < 0x99 && g_mouseYInt < 0x66) {
                DrawSmallPanel(0x89, 0x56, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x5c, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 10.0) >= 0) {
                        g_suppliesWater += 500;
                        gold -= ceil(price * 10.0);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x75 && g_mouseXInt < 0x89 && g_mouseYInt < 0x85) {
                DrawSmallPanel(0x79, 0x75, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x7b, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesMeat - 500 > -1) {
                    g_suppliesMeat -= 500;
                    gold += ceil(price * 30.0);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x75 && g_mouseXInt < 0x99 && g_mouseYInt < 0x85) {
                DrawSmallPanel(0x89, 0x75, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x7b, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 30.0) >= 0) {
                        g_suppliesMeat += 500;
                        gold -= ceil(price * 30.0);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x94 && g_mouseXInt < 0x89 && g_mouseYInt < 0xa4) {
                DrawSmallPanel(0x79, 0x94, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x9a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesFruit - 500 > -1) {
                    g_suppliesFruit -= 500;
                    gold += ceil(price * 50.0);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x94 && g_mouseXInt < 0x99 && g_mouseYInt < 0xa4) {
                DrawSmallPanel(0x89, 0x94, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x9a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 50.0) >= 0) {
                        g_suppliesFruit += 500;
                        gold -= ceil(price * 50.0);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x89 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0x79, 0xb0, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0xb6, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesRum - 500 > -1) {
                    g_suppliesRum -= 500;
                    gold += ceil(price * 100.0);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x99 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0x89, 0xb0, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0xb6, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 100.0) >= 0) {
                        g_suppliesRum += 500;
                        gold -= ceil(price * 100.0);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
        } else {
            /* MATERIALS: Sailcloth, Planks and Small arms, 10 units a click, and the BUY box. */
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x56 && g_mouseXInt < 0x89 && g_mouseYInt < 0x66) {
                DrawSmallPanel(0x79, 0x56, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x5c, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesSailcloth - 10 > -1) {
                    g_suppliesSailcloth -= 10;
                    gold += ceil(price * 20);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x56 && g_mouseXInt < 0x99 && g_mouseYInt < 0x66) {
                DrawSmallPanel(0x89, 0x56, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x5c, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 < g_player.cargoCapacity) {
                    if (gold - ceil(price * 20) >= 0) {
                        g_suppliesSailcloth += 10;
                        gold -= ceil(price * 20);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x75 && g_mouseXInt < 0x89 && g_mouseYInt < 0x85) {
                DrawSmallPanel(0x79, 0x75, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x7b, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesPlanks - 10 > -1) {
                    g_suppliesPlanks -= 10;
                    gold += ceil(price * 40);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x75 && g_mouseXInt < 0x99 && g_mouseYInt < 0x85) {
                DrawSmallPanel(0x89, 0x75, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x7b, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 40) >= 0) {
                        g_suppliesPlanks += 10;
                        gold -= ceil(price * 40);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0x94 && g_mouseXInt < 0x89 && g_mouseYInt < 0xa4) {
                DrawSmallPanel(0x79, 0x94, 2, 2, 4);
                DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 0x7f, 0x9a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (g_suppliesSmallArms - 10 >= 0) {
                    g_suppliesSmallArms -= 10;
                    gold += ceil(price * 15);
                    cargoTons -= 1.0;
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            if (g_mouseXInt > 0x89 && g_mouseYInt > 0x94 && g_mouseXInt < 0x99 && g_mouseYInt < 0xa4) {
                DrawSmallPanel(0x89, 0x94, 2, 2, 4);
                DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 0x8f, 0x9a, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (cargoTons + 1 <= g_player.cargoCapacity) {
                    if (gold - ceil(price * 15) >= 0) {
                        g_suppliesSmallArms += 10;
                        gold -= ceil(price * 15);
                        cargoTons += 1.0;
                    }
                }
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                delay(delayMs);
                delay(g_delayTable[DELAY_BUTTON]);
            }
            /* BUY: the ammunition page. */
            if (g_mouseXInt > 0x79 && g_mouseYInt > 0xb0 && g_mouseXInt < 0x99 && g_mouseYInt < 0xc0) {
                DrawSmallPanel(0x79, 0xb0, 4, 2, 4);
                DrawTextInColor(0x2c, "BUY", g_smallFont, g_drawSurface, 0x7f, 0xb6, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
                RunAmmunitionScreen(portIndex, gold, cargoTons);
                gold = g_player.gold;
                cargoTons = g_player.cargoLoad;
                CopySurface(g_panelImageUnk, g_drawSurface);
                AdvanceAnimFrame();
                DrawSuppliesScreen(portIndex, showMaterials, gold, cargoTons);
            }
        }
    }
    CopySurface(g_panelImageUnk, g_drawSurface);
    ShowSurface(g_drawSurface);
}
