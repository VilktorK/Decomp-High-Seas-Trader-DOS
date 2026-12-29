#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x0005719F */
void DrawCargoTable(void)
{
    char units[12];
    char cargo[20];
    int i;
    int y;

    CopySurface(g_panelImageUnk, g_drawSurface);
    for (i = 0; i < 15; i++) {
        switch (i) {
        case 0:
            sprintf(units, "%d", g_shipGoodUnits0);
            sprintf(cargo, "%d", g_workCargo0);
            break;
        case 1:
            sprintf(units, "%d", g_shipGoodUnits1);
            sprintf(cargo, "%d", g_workCargo1);
            break;
        case 2:
            sprintf(units, "%d", g_shipGoodUnits2);
            sprintf(cargo, "%d", g_workCargo2);
            break;
        case 3:
            sprintf(units, "%d", g_shipGoodUnits3);
            sprintf(cargo, "%d", g_workCargo3);
            break;
        case 4:
            sprintf(units, "%d", g_shipGoodUnits4);
            sprintf(cargo, "%d", g_workCargo4);
            break;
        case 5:
            sprintf(units, "%d", g_shipGoodUnits5);
            sprintf(cargo, "%d", g_workCargo5);
            break;
        case 6:
            sprintf(units, "%d", g_shipGoodUnits6);
            sprintf(cargo, "%d", g_workCargo6);
            break;
        case 7:
            sprintf(units, "%d", g_shipGoodUnits7);
            sprintf(cargo, "%d", g_workCargo7);
            break;
        case 8:
            sprintf(units, "%d", g_shipGoodUnits8);
            sprintf(cargo, "%d", g_workCargo8);
            break;
        case 9:
            sprintf(units, "%d", g_shipGoodUnits9);
            sprintf(cargo, "%d", g_workCargo9);
            break;
        case 10:
            sprintf(units, "%d", g_shipGoodUnits10);
            sprintf(cargo, "%d", g_workCargo10);
            break;
        case 11:
            sprintf(units, "%d", g_shipGoodUnits11);
            sprintf(cargo, "%d", g_workCargo11);
            break;
        case 12:
            sprintf(units, "%d", g_shipGoodUnits12);
            sprintf(cargo, "%d", g_workCargo12);
            break;
        case 13:
            sprintf(units, "%d", g_shipGoodUnits13);
            sprintf(cargo, "%d", g_workCargo13);
            break;
        case 14:
            sprintf(units, "%d", g_shipGoodUnits14);
            sprintf(cargo, "%d", g_workCargo14);
            break;
        }
        DrawText(units, g_textFont, g_drawSurface, 172, y = i * 10 + 15, 0, 0);
        DrawText(cargo, g_textFont, g_drawSurface, 228, y, 0, 0);
    }

    sprintf(units, "%d", labs(g_workCargo0 - g_player.cargo[0]));
    if (g_workCargo0 > g_player.cargo[0]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 15, 0, 0);
    }
    if (g_workCargo0 < g_player.cargo[0]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 15, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo1 - g_player.cargo[1]));
    if (g_workCargo1 > g_player.cargo[1]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 25, 0, 0);
    }
    if (g_workCargo1 < g_player.cargo[1]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 25, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo2 - g_player.cargo[2]));
    if (g_workCargo2 > g_player.cargo[2]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 35, 0, 0);
    }
    if (g_workCargo2 < g_player.cargo[2]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 35, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo3 - g_player.cargo[3]));
    if (g_workCargo3 > g_player.cargo[3]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 45, 0, 0);
    }
    if (g_workCargo3 < g_player.cargo[3]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 45, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo4 - g_player.cargo[4]));
    if (g_workCargo4 > g_player.cargo[4]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 55, 0, 0);
    }
    if (g_workCargo4 < g_player.cargo[4]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 55, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo5 - g_player.cargo[5]));
    if (g_workCargo5 > g_player.cargo[5]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 65, 0, 0);
    }
    if (g_workCargo5 < g_player.cargo[5]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 65, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo6 - g_player.cargo[6]));
    if (g_workCargo6 > g_player.cargo[6]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 75, 0, 0);
    }
    if (g_workCargo6 < g_player.cargo[6]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 75, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo7 - g_player.cargo[7]));
    if (g_workCargo7 > g_player.cargo[7]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 85, 0, 0);
    }
    if (g_workCargo7 < g_player.cargo[7]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 85, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo8 - g_player.cargo[8]));
    if (g_workCargo8 > g_player.cargo[8]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 95, 0, 0);
    }
    if (g_workCargo8 < g_player.cargo[8]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 95, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo9 - g_player.cargo[9]));
    if (g_workCargo9 > g_player.cargo[9]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 105, 0, 0);
    }
    if (g_workCargo9 < g_player.cargo[9]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 105, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo10 - g_player.cargo[10]));
    if (g_workCargo10 > g_player.cargo[10]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 115, 0, 0);
    }
    if (g_workCargo10 < g_player.cargo[10]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 115, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo11 - g_player.cargo[11]));
    if (g_workCargo11 > g_player.cargo[11]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 125, 0, 0);
    }
    if (g_workCargo11 < g_player.cargo[11]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 125, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo12 - g_player.cargo[12]));
    if (g_workCargo12 > g_player.cargo[12]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 135, 0, 0);
    }
    if (g_workCargo12 < g_player.cargo[12]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 135, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo13 - g_player.cargo[13]));
    if (g_workCargo13 > g_player.cargo[13]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 145, 0, 0);
    }
    if (g_workCargo13 < g_player.cargo[13]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 145, 0, 0);
    }
    sprintf(units, "%d", labs(g_workCargo14 - g_player.cargo[14]));
    if (g_workCargo14 > g_player.cargo[14]) {
        DrawText(units, g_redFont, g_drawSurface, 85, 155, 0, 0);
    }
    if (g_workCargo14 < g_player.cargo[14]) {
        DrawText(units, g_textFont, g_drawSurface, 85, 155, 0, 0);
    }

    sprintf(cargo, "%d/%d", (int)g_player.cargoLoad, g_player.cargoCapacity);
    DrawText(cargo, g_textFont, g_drawSurface, 260, 168, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00057C04 */
void ResetWorkCargo(void)
{
    g_shipGoodUnits0 = g_shipGoodBase0;
    g_shipGoodUnits1 = g_shipGoodBase1;
    g_shipGoodUnits2 = g_shipGoodBase2;
    g_shipGoodUnits3 = g_shipGoodBase3;
    g_shipGoodUnits4 = g_workStartUnk4;
    g_shipGoodUnits5 = g_shipGoodBase5;
    g_shipGoodUnits6 = g_shipGoodBase6;
    g_shipGoodUnits7 = g_shipGoodBase7;
    g_shipGoodUnits8 = g_shipGoodBase8;
    g_shipGoodUnits9 = g_shipGoodBase9;
    g_shipGoodUnits10 = g_shipGoodBase10;
    g_shipGoodUnits11 = g_shipGoodBase11;
    g_shipGoodUnits12 = g_workStartUnk12;
    g_shipGoodUnits13 = g_workStartUnk13;
    g_shipGoodUnits14 = g_shipGoodBase14;
    g_workCargo0 = g_player.cargo[0];
    g_workCargo1 = g_player.cargo[1];
    g_workCargo2 = g_player.cargo[2];
    g_workCargo3 = g_player.cargo[3];
    g_workCargo4 = g_player.cargo[4];
    g_workCargo5 = g_player.cargo[5];
    g_workCargo6 = g_player.cargo[6];
    g_workCargo7 = g_player.cargo[7];
    g_workCargo8 = g_player.cargo[8];
    g_workCargo9 = g_player.cargo[9];
    g_workCargo10 = g_player.cargo[10];
    g_workCargo11 = g_player.cargo[11];
    g_workCargo12 = g_player.cargo[12];
    g_workCargo13 = g_player.cargo[13];
    g_workCargo14 = g_player.cargo[14];
}

/* FUNCTION: HST 0x00057D53 */
void CopyRankTitle(char *title, unsigned char rank)
{
    switch (rank) {
    case 0:
        strcpy(title, "Peddler");
        break;
    case 1:
        strcpy(title, "Journeyman");
        break;
    case 2:
        strcpy(title, "Tradesman");
        break;
    case 3:
        strcpy(title, "Merchant");
        break;
    case 4:
        strcpy(title, "Master merchant");
        break;
    case 5:
        strcpy(title, "Viscount");
        break;
    }
}

/* FUNCTION: HST 0x00057DB3 */
int CalcEstate(void)
{
    int estate;
    int i;

    estate = 820000;
    for (i = 0; i < 5; i++) {
        estate += g_bankAccounts[i].bankBalance;
    }
    estate += g_player.gold;
    return estate;
}
