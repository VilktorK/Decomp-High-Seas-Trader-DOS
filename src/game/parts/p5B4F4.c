#include <string.h>

/* The Records book (RunRecordsScreen calls DrawRecordsScreen with the page, 0 to 3).
 * DRAW_NUMBER_RIGHT draws a number with its right edge near rightX: four pixels to the left for each character. */
#define DRAW_NUMBER_RIGHT(value, rightX, y)                                                          \
    do {                                                                                             \
        sprintf(buf, "%d", (value));                                                                 \
        DrawTextInColor(0x20, buf, g_smallFont, g_drawSurface, (rightX) - strlen(buf) * 4, (y), NULL, 0); \
    } while (0)

#include "hst.h"

/* FUNCTION: HST 0x0005B4F4 */
void DrawRecordsScreen(char page)
{
    int i;
    char goodName[20];
    char buf[52];

    CopySurface(g_sceneImage, g_drawSurface);
    DrawSurfaceLine(g_drawSurface, 0x1a, 0x15, 0x11f, 0x15, 0x20, NULL);
    sprintf(buf, "%s %s.", "Records of the", g_player.shipName);
    DrawText(buf, g_textFont, g_drawSurface, 0x21, 0xa, NULL, 0);
    sprintf(buf, "%s %d", "Page", page + 1);
    DrawText(buf, g_textFont, g_drawSurface, 0xec, 0xa, NULL, 0);
    if (page == 0) {
        DrawSurfaceLine(g_drawSurface, 0x58, 0x9a, 0x11f, 0x9a, 0x20, NULL);
        DrawSurfaceLine(g_drawSurface, 0x58, 0xa4, 0x11f, 0xa4, 0x20, NULL);
        DrawText("Last yr.", g_textFont, g_drawSurface, 0x5c, 0x17, NULL, 0);
        DrawText("Curr.", g_textFont, g_drawSurface, 0x92, 0x17, NULL, 0);
        DrawText("Last yr.", g_textFont, g_drawSurface, 0xc6, 0x17, NULL, 0);
        DrawText("Curr.", g_textFont, g_drawSurface, 0xfc, 0x17, NULL, 0);
        DrawText("Opening", g_textFont, g_drawSurface, 0x18, 0x21, NULL, 0);
        DrawText("Expenses", g_textFont, g_drawSurface, 0x70, 0x2d, NULL, 0);
        DrawText("Income", g_textFont, g_drawSurface, 0xe0, 0x2d, NULL, 0);
        DrawText("Cargo", g_textFont, g_drawSurface, 0x18, 0x37, NULL, 0);
        DrawText("Supplies", g_textFont, g_drawSurface, 0x18, 0x41, NULL, 0);
        DrawText("Arms", g_textFont, g_drawSurface, 0x18, 0x4b, NULL, 0);
        DrawText("Ships", g_textFont, g_drawSurface, 0x18, 0x55, NULL, 0);
        DrawText("Repairs", g_textFont, g_drawSurface, 0x18, 0x5f, NULL, 0);
        DrawText("Passengers", g_textFont, g_drawSurface, 0x18, 0x69, NULL, 0);
        DrawText("Wages", g_textFont, g_drawSurface, 0x18, 0x73, NULL, 0);
        DrawText("Bank fees", g_textFont, g_drawSurface, 0x18, 0x7d, NULL, 0);
        DrawText("Taxes", g_textFont, g_drawSurface, 0x18, 0x87, NULL, 0);
        DrawText("Personal", g_textFont, g_drawSurface, 0x18, 0x91, NULL, 0);
        DrawText("Total", g_textFont, g_drawSurface, 0x18, 0x9b, NULL, 0);
        DrawText("Profit", g_textFont, g_drawSurface, 0x18, 0xa5, NULL, 0);
        DrawText("Balance", g_textFont, g_drawSurface, 0x18, 0xaf, NULL, 0);
        DRAW_NUMBER_RIGHT(g_ledgers[0].openingGold, 0xb5, 0x23);
        DRAW_NUMBER_RIGHT(g_ledgers[1].openingGold, 0x84, 0x23);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense0Unk * -1, 0x84, 0x39);
        DRAW_NUMBER_RIGHT(g_ledgers[1].income9Unk, 0xee, 0x39);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense1Unk * -1, 0x84, 0x43);
        DRAW_NUMBER_RIGHT(g_ledgers[1].income10Unk, 0xee, 0x43);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense2Unk * -1, 0x84, 0x4d);
        DRAW_NUMBER_RIGHT(g_ledgers[1].income11Unk, 0xee, 0x4d);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense3Unk * -1, 0x84, 0x57);
        DRAW_NUMBER_RIGHT(g_ledgers[1].income12Unk, 0xee, 0x57);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense4Unk * -1, 0x84, 0x61);
        DRAW_NUMBER_RIGHT(g_ledgers[1].passengerIncomeUnk, 0xee, 0x6b);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense5Unk * -1, 0x84, 0x75);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense6Unk * -1, 0x84, 0x7f);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense7Unk * -1, 0x84, 0x89);
        DRAW_NUMBER_RIGHT(g_ledgers[1].expense8Unk * -1, 0x84, 0x93);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense0Unk * -1, 0xb5, 0x39);
        DRAW_NUMBER_RIGHT(g_ledgers[0].income9Unk, 0x11f, 0x39);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense1Unk * -1, 0xb5, 0x43);
        DRAW_NUMBER_RIGHT(g_ledgers[0].income10Unk, 0x11f, 0x43);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense2Unk * -1, 0xb5, 0x4d);
        DRAW_NUMBER_RIGHT(g_ledgers[0].income11Unk, 0x11f, 0x4d);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense3Unk * -1, 0xb5, 0x57);
        DRAW_NUMBER_RIGHT(g_ledgers[0].income12Unk, 0x11f, 0x57);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense4Unk * -1, 0xb5, 0x61);
        DRAW_NUMBER_RIGHT(g_ledgers[0].passengerIncomeUnk, 0x11f, 0x6b);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense5Unk * -1, 0xb5, 0x75);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense6Unk * -1, 0xb5, 0x7f);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense7Unk * -1, 0xb5, 0x89);
        DRAW_NUMBER_RIGHT(g_ledgers[0].expense8Unk * -1, 0xb5, 0x93);
        {
            int expenses;
            int income;
            int lastExpenses;
            int lastIncome;

            lastExpenses = g_ledgers[1].expense0Unk;
            lastExpenses += g_ledgers[1].expense1Unk;
            lastExpenses += g_ledgers[1].expense2Unk;
            lastExpenses += g_ledgers[1].expense3Unk;
            lastExpenses += g_ledgers[1].expense4Unk;
            lastExpenses += g_ledgers[1].expense5Unk;
            lastExpenses += g_ledgers[1].expense6Unk;
            lastExpenses += g_ledgers[1].expense7Unk;
            lastExpenses += g_ledgers[1].expense8Unk;
            lastIncome = g_ledgers[1].income9Unk;
            lastIncome += g_ledgers[1].income10Unk;
            lastIncome += g_ledgers[1].income11Unk;
            lastIncome += g_ledgers[1].income12Unk;
            lastIncome += g_ledgers[1].passengerIncomeUnk;
            DRAW_NUMBER_RIGHT(lastExpenses * -1, 0x84, 0x9d);
            DRAW_NUMBER_RIGHT(lastIncome, 0xee, 0x9d);
            expenses = g_ledgers[0].expense0Unk;
            expenses += g_ledgers[0].expense1Unk;
            expenses += g_ledgers[0].expense2Unk;
            expenses += g_ledgers[0].expense3Unk;
            expenses += g_ledgers[0].expense4Unk;
            expenses += g_ledgers[0].expense5Unk;
            expenses += g_ledgers[0].expense6Unk;
            expenses += g_ledgers[0].expense7Unk;
            expenses += g_ledgers[0].expense8Unk;
            income = g_ledgers[0].income9Unk;
            income += g_ledgers[0].income10Unk;
            income += g_ledgers[0].income11Unk;
            income += g_ledgers[0].income12Unk;
            income += g_ledgers[0].passengerIncomeUnk;
            DRAW_NUMBER_RIGHT(expenses * -1, 0xb5, 0x9d);
            DRAW_NUMBER_RIGHT(income, 0x11f, 0x9d);
            DRAW_NUMBER_RIGHT(lastIncome - lastExpenses, 0x84, 0xa7);
            DRAW_NUMBER_RIGHT(income - expenses, 0xb5, 0xa7);
            DRAW_NUMBER_RIGHT(g_player.gold, 0xb5, 0xb1);
        }
    }
    if (page == 1) {
        int amount;
        g_player.cargoLoad = CalcTotalTons();
        DrawText("Tonnage:", g_textFont, g_drawSurface, 0x1e, 0x19, NULL, 0);
        DrawText("Total:", g_textFont, g_drawSurface, 0x1e, 0x23, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargoCapacity, 0x54, 0x24);
        DrawText("Free:", g_textFont, g_drawSurface, 0x1e, 0x2d, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargoCapacity - (int)g_player.cargoLoad, 0x54, 0x2e);
        amount = CalcCargoTons();
        DrawText("Cargo:", g_textFont, g_drawSurface, 0x6c, 0x23, NULL, 0);
        DRAW_NUMBER_RIGHT(amount, 0xa1, 0x24);
        amount = CalcSupplyTons();
        DrawText("Supp:", g_textFont, g_drawSurface, 0x6c, 0x2d, NULL, 0);
        DRAW_NUMBER_RIGHT(amount, 0xa1, 0x2e);
        amount = CalcCannonTons();
        DrawText("Cannon:", g_textFont, g_drawSurface, 0xc2, 0x23, NULL, 0);
        DRAW_NUMBER_RIGHT(amount, 0xfb, 0x24);
        amount = CalcPassengerTons();
        DrawText("Psgr:", g_textFont, g_drawSurface, 0xc2, 0x2d, NULL, 0);
        DRAW_NUMBER_RIGHT(amount, 0xfb, 0x2e);
        DrawText("Cargo Manifest:", g_textFont, g_drawSurface, 0x1e, 0x43, NULL, 0);
        DrawTextInColor(0x20, "ABOARD", g_smallFont, g_drawSurface, 0x56, 0x56, NULL, 0);
        DrawTextInColor(0x20, "PRICE", g_smallFont, g_drawSurface, 0x7c, 0x56, NULL, 0);
        DrawTextInColor(0x20, "ABOARD", g_smallFont, g_drawSurface, 0xe2, 0x56, NULL, 0);
        DrawTextInColor(0x20, "PRICE", g_smallFont, g_drawSurface, 0x108, 0x56, NULL, 0);
        DrawText("Coffee", g_textFont, g_drawSurface, 0x25, 0x5d, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[0], 0x66, 0x60);
        if (g_player.cargo[0] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[0], 0x8a, 0x60);
        }
        DrawText("Grain", g_textFont, g_drawSurface, 0x25, 0x67, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[1], 0x66, 0x6a);
        if (g_player.cargo[1] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[1], 0x8a, 0x6a);
        }
        DrawText("Sugar", g_textFont, g_drawSurface, 0x25, 0x71, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[2], 0x66, 0x74);
        if (g_player.cargo[2] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[2], 0x8a, 0x74);
        }
        DrawText("Tea", g_textFont, g_drawSurface, 0x25, 0x7b, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[3], 0x66, 0x7e);
        if (g_player.cargo[3] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[3], 0x8a, 0x7e);
        }
        DrawText("Arms", g_textFont, g_drawSurface, 0x25, 0x85, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[4], 0x66, 0x88);
        if (g_player.cargo[4] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[4], 0x8a, 0x88);
        }
        DrawText("Cotton", g_textFont, g_drawSurface, 0x25, 0x8f, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[5], 0x66, 0x92);
        if (g_player.cargo[5] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[5], 0x8a, 0x92);
        }
        DrawText("Wool", g_textFont, g_drawSurface, 0x25, 0x99, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[6], 0x66, 0x9c);
        if (g_player.cargo[6] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[6], 0x8a, 0x9c);
        }
        DrawText("Furs", g_textFont, g_drawSurface, 0x25, 0xa3, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[7], 0x66, 0xa6);
        if (g_player.cargo[7] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[7], 0x8a, 0xa6);
        }
        DrawText("Ivory", g_textFont, g_drawSurface, 0xaa, 0x5d, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[8], 0xf2, 0x60);
        if (g_player.cargo[8] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[8], 0x116, 0x60);
        }
        DrawText("Jewelry", g_textFont, g_drawSurface, 0xaa, 0x67, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[9], 0xf2, 0x6a);
        if (g_player.cargo[9] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[9], 0x116, 0x6a);
        }
        DrawText("Silk", g_textFont, g_drawSurface, 0xaa, 0x71, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[10], 0xf2, 0x74);
        if (g_player.cargo[10] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[10], 0x116, 0x74);
        }
        DrawText("Spices", g_textFont, g_drawSurface, 0xaa, 0x7b, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[11], 0xf2, 0x7e);
        if (g_player.cargo[11] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[11], 0x116, 0x7e);
        }
        DrawText("Liquor", g_textFont, g_drawSurface, 0xaa, 0x85, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[12], 0xf2, 0x88);
        if (g_player.cargo[12] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[12], 0x116, 0x88);
        }
        DrawText("Opium", g_textFont, g_drawSurface, 0xaa, 0x8f, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[13], 0xf2, 0x92);
        if (g_player.cargo[13] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[13], 0x116, 0x92);
        }
        DrawText("Tobacco", g_textFont, g_drawSurface, 0xaa, 0x99, NULL, 0);
        DRAW_NUMBER_RIGHT(g_player.cargo[14], 0xf2, 0x9c);
        if (g_player.cargo[14] != 0) {
            DRAW_NUMBER_RIGHT(g_goodAvgPrice[14], 0x116, 0x9c);
        }
    }
    if (page == 2) {
        DrawText("Passenger Manifest:", g_textFont, g_drawSurface, 0x25, 0x1e, NULL, 0);
        if (g_player.passengerCount == 0) {
            DrawText("There are no passengers on board.", g_textFont, g_drawSurface, 0x25, 0x2d, NULL, 0);
        } else {
            for (i = 0; i < g_player.passengerCount; i++) {
                int good;
                sprintf(buf, "%s %s", "Destination:", g_ports[g_passengers[i].destinationPort].name);
                DrawText(buf, g_textFont, g_drawSurface, 0x25, 45 * i + 60, NULL, 0);
                good = g_passengers[i].tag2Unk;
                if (good == -1)
                    strcpy(goodName, "None");
                else
                    CopyGoodName(goodName, good);
                sprintf(buf, "%s %d %s %s", "Cargo:", g_passengers[i].refUnk, "ton/s of", goodName);
                DrawText(buf, g_textFont, g_drawSurface, 0x25, 45 * i + 70, NULL, 0);
                sprintf(buf, "%s %d", "Pay:", g_passengers[i].goldReward);
                DrawText(buf, g_textFont, g_drawSurface, 0x25, 45 * i + 80, NULL, 0);
            }
        }
    }
    if (page == 3) {
        int rowY;
        rowY = 0x3c;
        DrawText("Bank Accounts", g_textFont, g_drawSurface, 0x25, 0x19, NULL, 0);
        DrawSurfaceLine(g_drawSurface, 0x1a, 0x24, 0x11f, 0x24, 0x20, NULL);
        DrawText("Nation", g_textFont, g_drawSurface, 0x25, 0x32, NULL, 0);
        DrawText("Interest", g_textFont, g_drawSurface, 0x8c, 0x32, NULL, 0);
        DrawText("Balance", g_textFont, g_drawSurface, 0xc8, 0x32, NULL, 0);
        for (i = 0; i < 5; i++) {
            CopyCapturedNationName(i, buf);
            DrawText(buf, g_textFont, g_drawSurface, 0x25, rowY, NULL, 0);
            sprintf(buf, "%d%%", g_bankAccounts[i].bankRate);
            DrawText(buf, g_textFont, g_drawSurface, 0x8c, rowY, NULL, 0);
            sprintf(buf, "%d", g_bankAccounts[i].bankBalance);
            DrawText(buf, g_textFont, g_drawSurface, 0xc8, rowY, NULL, 0);
            rowY = rowY + 0x14;
        }
    }
    DrawSmallPanel(0x88, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    if (page > 0) {
        DrawSmallPanel(0x58, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x5e, 0xbe, NULL, 0);
    }
    if (page < 3) {
        DrawSmallPanel(0xb8, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xbe, 0xbe, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}
