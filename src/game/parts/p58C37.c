/* Part p58C37 of the area game (unit u53AA1): the plunder screen (RunPlunderScreen), the name of a captured
 * nation (CopyCapturedNationName) and the relation text of two nations (DescribeNationRelation). The original is
 * the code at 0x58C37 to 0x59896.
 */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00058C37 */
void RunPlunderScreen(char shipIndex)
{
    float nextLoad;
    float startLoad;
    int roll;
    int row;

    FadeOutPalette(0);
    ShapeCursor(0);
    g_player.cargoLoad = CalcTotalTons();
    startLoad = g_player.cargoLoad;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase0 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase1 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase2 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase3 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_workStartUnk4 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase5 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase6 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase7 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase8 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase9 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase10 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase11 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_workStartUnk12 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_workStartUnk13 = RandomBelow(8) + 1;
    roll = RandomBelow(10);
    if (roll < 2)
        g_shipGoodBase14 = RandomBelow(8) + 1;
    do {
        roll = RandomBelow(15);
    } while (roll == 4 || roll == 12 || roll == 13);
    if (roll == 0)
        g_shipGoodBase0 += RandomBelow(20) + 5;
    if (roll == 1)
        g_shipGoodBase1 += RandomBelow(20) + 5;
    if (roll == 2)
        g_shipGoodBase2 += RandomBelow(20) + 5;
    if (roll == 3)
        g_shipGoodBase3 += RandomBelow(20) + 5;
    if (roll == 5)
        g_shipGoodBase5 += RandomBelow(20) + roll;
    if (roll == 6)
        g_shipGoodBase6 += RandomBelow(20) + 5;
    if (roll == 7)
        g_shipGoodBase7 += RandomBelow(20) + 5;
    if (roll == 8)
        g_shipGoodBase8 += RandomBelow(20) + 5;
    if (roll == 9)
        g_shipGoodBase9 += RandomBelow(20) + 5;
    if (roll == 10)
        g_shipGoodBase10 += RandomBelow(20) + 5;
    if (roll == 11)
        g_shipGoodBase11 += RandomBelow(20) + 5;
    if (roll == 14)
        g_shipGoodBase14 += RandomBelow(20) + 5;
    ResetWorkCargo();
    LoadLbm("plunder1.lbm", g_panelImageUnk, 0);
    LoadLbm("fontred.lbm", g_seaViewImage, 0);
    LoadPaletteFile(g_palette, "fontred.pal");
    SetVgaPalette(g_palette);
    g_redFont = CreateTrimmedFont(g_seaViewImage, 0, 14, 10, 2, 2);
    DrawCargoTable();
    FadeInPalette(g_palette, 0);
    AwardPlunderGold(shipIndex);
    DrawCargoTable();
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 0xf3 && g_mouseYInt > 0xb3 && g_mouseXInt < 0x112 && g_mouseYInt < 0xbd &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            g_player.cargoLoad = startLoad;
            ResetWorkCargo();
            DrawCargoTable();
        }
        if (g_mouseXInt > 0xd0 && g_mouseYInt > 0xb3 && g_mouseXInt < 0xee && g_mouseYInt < 0xbd && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            g_player.cargo[0] = g_workCargo0;
            g_player.cargo[1] = g_workCargo1;
            g_player.cargo[2] = g_workCargo2;
            g_player.cargo[3] = g_workCargo3;
            g_player.cargo[4] = g_workCargo4;
            g_player.cargo[5] = g_workCargo5;
            g_player.cargo[6] = g_workCargo6;
            g_player.cargo[7] = g_workCargo7;
            g_player.cargo[8] = g_workCargo8;
            g_player.cargo[9] = g_workCargo9;
            g_player.cargo[10] = g_workCargo10;
            g_player.cargo[11] = g_workCargo11;
            g_player.cargo[12] = g_workCargo12;
            g_player.cargo[13] = g_workCargo13;
            g_player.cargo[14] = g_workCargo14;
            g_player.cargoLoad = CalcTotalTons();
            free(g_redFont);
            if (g_stormActive != 0) {
                LoadPaletteFile(g_palette, "storm.pal");
                LoadLbm("storm.lbm", g_seaViewImage, 0);
            } else {
                LoadPaletteFile(g_palette, "calm.pal");
                LoadLbm("calm.lbm", g_seaViewImage, 0);
            }
            break;
        }
        if (g_mouseXInt > 0xa1 && g_mouseYInt > 0xb3 && g_mouseXInt < 0xc1 && g_mouseYInt < 0xc3 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            ShowSurface(g_drawSurface);
            delay(50);
            DrawCargoTable();
            if (g_player.passengerCount > 0)
                ChooseStrandedPassengers();
            DrawCargoTable();
        }
        if (g_mouseXInt > 0xcb && g_mouseYInt > 0xf && g_mouseXInt < 0xd5 && g_mouseYInt < 0xa3) {
            row = g_mouseYInt = (g_mouseYInt - 0xf) / 10;
            switch (row) {
            case 0:
                if (g_workCargo0 > 0) {
                    g_workCargo0 = g_workCargo0 - 1;
                    g_shipGoodUnits0++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 1:
                if (g_workCargo1 > 0) {
                    g_workCargo1 = g_workCargo1 - 1;
                    g_shipGoodUnits1++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 2:
                if (g_workCargo2 > 0) {
                    g_workCargo2 = g_workCargo2 - 1;
                    g_shipGoodUnits2++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 3:
                if (g_workCargo3 > 0) {
                    g_workCargo3 = g_workCargo3 - 1;
                    g_shipGoodUnits3++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 4:
                if (g_workCargo4 > 0) {
                    g_workCargo4 = g_workCargo4 - 1;
                    g_shipGoodUnits4++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 5:
                if (g_workCargo5 > 0) {
                    g_workCargo5 = g_workCargo5 - 1;
                    g_shipGoodUnits5++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 6:
                if (g_workCargo6 > 0) {
                    g_workCargo6 = g_workCargo6 - 1;
                    g_shipGoodUnits6++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 7:
                if (g_workCargo7 > 0) {
                    g_workCargo7 = g_workCargo7 - 1;
                    g_shipGoodUnits7++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 8:
                if (g_workCargo8 > 0) {
                    g_workCargo8 = g_workCargo8 - 1;
                    g_shipGoodUnits8++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 9:
                if (g_workCargo9 > 0) {
                    g_workCargo9 = g_workCargo9 - 1;
                    g_shipGoodUnits9++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 10:
                if (g_workCargo10 > 0) {
                    g_workCargo10 = g_workCargo10 - 1;
                    g_shipGoodUnits10++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 11:
                if (g_workCargo11 > 0) {
                    g_workCargo11 = g_workCargo11 - 1;
                    g_shipGoodUnits11++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 12:
                if (g_workCargo12 > 0) {
                    g_workCargo12 = g_workCargo12 - 1;
                    g_shipGoodUnits12++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 13:
                if (g_workCargo13 > 0) {
                    g_workCargo13 = g_workCargo13 - 1;
                    g_shipGoodUnits13++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            case 14:
                if (g_workCargo14 > 0) {
                    g_workCargo14 = g_workCargo14 - 1;
                    g_shipGoodUnits14++;
                    g_player.cargoLoad = g_player.cargoLoad + -1.0F;
                }
                break;
            }
            DrawCargoTable();
            delay(g_scrollDelay);
        }
        if (g_mouseXInt <= 0xd5 || g_mouseYInt <= 0xf || g_mouseXInt >= 0xde || g_mouseYInt >= 0xa3)
            continue;
        row = g_mouseYInt - 0xf;
        g_mouseYInt = row / 10;
        nextLoad = 1.0F + g_player.cargoLoad;
        if (nextLoad <= g_player.cargoCapacity) {
            switch (g_mouseYInt) {
            case 0:
                if (g_shipGoodUnits0 > 0) {
                    g_shipGoodUnits0 = g_shipGoodUnits0 - 1;
                    g_workCargo0++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 1:
                if (g_shipGoodUnits1 > 0) {
                    g_shipGoodUnits1 = g_shipGoodUnits1 - 1;
                    g_workCargo1++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 2:
                if (g_shipGoodUnits2 > 0) {
                    g_shipGoodUnits2 = g_shipGoodUnits2 - 1;
                    g_workCargo2++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 3:
                if (g_shipGoodUnits3 > 0) {
                    g_shipGoodUnits3 = g_shipGoodUnits3 - 1;
                    g_workCargo3++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 4:
                if (g_shipGoodUnits4 > 0) {
                    g_shipGoodUnits4 = g_shipGoodUnits4 - 1;
                    g_workCargo4++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 5:
                if (g_shipGoodUnits5 > 0) {
                    g_shipGoodUnits5 = g_shipGoodUnits5 - 1;
                    g_workCargo5++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 6:
                if (g_shipGoodUnits6 > 0) {
                    g_shipGoodUnits6 = g_shipGoodUnits6 - 1;
                    g_workCargo6++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 7:
                if (g_shipGoodUnits7 > 0) {
                    g_shipGoodUnits7 = g_shipGoodUnits7 - 1;
                    g_workCargo7++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 8:
                if (g_shipGoodUnits8 > 0) {
                    g_shipGoodUnits8 = g_shipGoodUnits8 - 1;
                    g_workCargo8++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 9:
                if (g_shipGoodUnits9 > 0) {
                    g_shipGoodUnits9 = g_shipGoodUnits9 - 1;
                    g_workCargo9++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 10:
                if (g_shipGoodUnits10 > 0) {
                    g_shipGoodUnits10 = g_shipGoodUnits10 - 1;
                    g_workCargo10++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 11:
                if (g_shipGoodUnits11 > 0) {
                    g_shipGoodUnits11 = g_shipGoodUnits11 - 1;
                    g_workCargo11++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 12:
                if (g_shipGoodUnits12 > 0) {
                    g_shipGoodUnits12 = g_shipGoodUnits12 - 1;
                    g_workCargo12++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 13:
                if (g_shipGoodUnits13 > 0) {
                    g_shipGoodUnits13 = g_shipGoodUnits13 - 1;
                    g_workCargo13++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            case 14:
                if (g_shipGoodUnits14 > 0) {
                    g_shipGoodUnits14 = g_shipGoodUnits14 - 1;
                    g_workCargo14++;
                    g_player.cargoLoad = 1.0F + g_player.cargoLoad;
                }
                break;
            }
        }
        DrawCargoTable();
        delay(g_scrollDelay);
    }
    DrawShipPanel();
    CopySurfaceRect(g_panelImageUnk, 0, 0x7d, 0x140, 0x4b, g_drawSurface, 0, 0x7d);
    DrawHeadingIndicatorUnk(2);
    StepViewSprite(2);
    DrawWindLevelSprite();
    g_seaScreenDirty = 1;
    FadeOutPalette(0);
}

/* FUNCTION: HST 0x000597B3 */
void CopyCapturedNationName(char nation, char *name)
{
    switch (nation) {
    case 0:
        strcpy(name, "Holland");
        break;
    case 1:
        strcpy(name, "England");
        break;
    case 2:
        strcpy(name, "Spain");
        break;
    case 3:
        strcpy(name, "France");
        break;
    case 4:
        strcpy(name, "Portugal");
        break;
    case 5:
        strcpy(name, "Neutral");
        break;
    }
}

/* FUNCTION: HST 0x00059812 */
char DescribeNationRelation(char nationA, char nationB, char *text)
{
    char relation;

    if (nationA < nationB) {
        relation = g_lastNationRelation[nationA][nationB];
    } else if (nationA > nationB) {
        relation = g_lastNationRelation[nationB][nationA];
    }
    if (relation == 0) {
        return 0;
    }
    if (relation == 1) {
        strcpy(text, ": Enemies");
    }
    if (relation == 2) {
        strcpy(text, ": Neutral");
    }
    if (relation == 3) {
        strcpy(text, ": Allies");
    }
    return 1;
}
