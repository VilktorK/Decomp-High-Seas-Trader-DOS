/* Part p1E1B9 of the area game: the market screen of a port (buying and selling goods, the average
 * prices, the trade quantity, the ledger for gold changes) and the bank screen (the nation's bank
 * balance and interest rate). The original is the code at 0x1E1B9 to 0x1F2E3, with the jump table of
 * DrawBankScreen in front of it.
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0001E1B9 */
void RunMarketScreen(int portIndex)
{
    char dirty;
    char unitIndex;
    char leaving;
    float savedLoad;
    int good;
    char palette[768];

    dirty = 0;
    leaving = 1;
    savedLoad = g_player.cargoLoad;
    g_player.cargoLoad = CalcTotalTons();
    FadeOutPalette(0);
    memcpy(palette, g_palette, 0x300);
    LoadLbm("trade007.lbm", g_sceneImage, 0);
    LoadLbm("fontred.lbm", g_seaViewImage, 0);
    LoadPaletteFile(g_palette, "fontred.pal");
    g_redFont = CreateTrimmedFont(g_seaViewImage, 0, 0xe, 10, 2, 2);
    CopySurface(g_sceneImage, g_drawSurface);
    ResetTransaction(portIndex);
    DrawPortGoodsTable(portIndex);
    ShowSurface(g_drawSurface);
    PlayMusic("market.xmi");
    FadeInPalette(g_palette, 0);

    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        HW_IDLE();
        if (g_mouseLeftHeld == 0)
            continue;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;

        /* Leave the market: confirm first when a trade was made. */
        if (g_mouseXInt > 0x119 && g_mouseYInt > 0xb5 && g_mouseXInt < 0x131 && g_mouseYInt < 0xbb
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (dirty != 0) {
                leaving = ConfirmLeaveTransaction();
                if (leaving != 0)
                    g_player.cargoLoad = savedLoad;
            }
            if (leaving != 0)
                break;
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            ShowSurface(g_drawSurface);
        }

        /* Reset the transaction. */
        if (g_mouseXInt > 0xf4 && g_mouseYInt > 0xb4 && g_mouseXInt < 0x112 && g_mouseYInt < 0xbd
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            dirty = 0;
            leaving = 1;
            ResetTransaction(portIndex);
            g_player.cargoLoad = savedLoad;
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            PlaySoundEffect(0x20);
            ShowSurface(g_drawSurface);
        }

        /* Commit the transaction: average prices, gold ledger, stocks and cargo of every good. */
        if (g_mouseXInt > 0xd2 && g_mouseYInt > 0xb5 && g_mouseXInt < 0xed && g_mouseYInt < 0xbb
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            dirty = 0;
            leaving = 1;
            savedLoad = g_player.cargoLoad;
            PlaySoundEffect(0x20);
            if (g_goodPendingUnits0 != 0)
                g_goodAvgPrice[0] = (g_goodPendingUnits0 * g_ports[portIndex].goodPrice[0]
                    + g_player.cargo[0] * g_goodAvgPrice[0]) / (g_player.cargo[0] + g_goodPendingUnits0);
            if (g_boughtUnits1 != 0)
                g_goodAvgPrice[1] = (g_boughtUnits1 * g_ports[portIndex].goodPrice[1]
                    + g_player.cargo[1] * g_goodAvgPrice[1]) / (g_player.cargo[1] + g_boughtUnits1);
            if (g_boughtUnits2 != 0)
                g_goodAvgPrice[2] = (g_boughtUnits2 * g_ports[portIndex].goodPrice[2]
                    + g_player.cargo[2] * g_goodAvgPrice[2]) / (g_player.cargo[2] + g_boughtUnits2);
            if (g_boughtUnits3 != 0)
                g_goodAvgPrice[3] = (g_boughtUnits3 * g_ports[portIndex].goodPrice[3]
                    + g_player.cargo[3] * g_goodAvgPrice[3]) / (g_player.cargo[3] + g_boughtUnits3);
            if (g_boughtUnits4 != 0)
                g_goodAvgPrice[4] = (g_boughtUnits4 * g_ports[portIndex].goodPrice[4]
                    + g_player.cargo[4] * g_goodAvgPrice[4]) / (g_player.cargo[4] + g_boughtUnits4);
            if (g_boughtUnits5 != 0)
                g_goodAvgPrice[5] = (g_boughtUnits5 * g_ports[portIndex].goodPrice[5]
                    + g_player.cargo[5] * g_goodAvgPrice[5]) / (g_player.cargo[5] + g_boughtUnits5);
            if (g_boughtUnits6 != 0)
                g_goodAvgPrice[6] = (g_boughtUnits6 * g_ports[portIndex].goodPrice[6]
                    + g_player.cargo[6] * g_goodAvgPrice[6]) / (g_player.cargo[6] + g_boughtUnits6);
            if (g_boughtUnits7 != 0)
                g_goodAvgPrice[7] = (g_boughtUnits7 * g_ports[portIndex].goodPrice[7]
                    + g_player.cargo[7] * g_goodAvgPrice[7]) / (g_player.cargo[7] + g_boughtUnits7);
            if (g_boughtUnits8 != 0)
                g_goodAvgPrice[8] = (g_boughtUnits8 * g_ports[portIndex].goodPrice[8]
                    + g_player.cargo[8] * g_goodAvgPrice[8]) / (g_player.cargo[8] + g_boughtUnits8);
            if (g_boughtUnits9 != 0)
                g_goodAvgPrice[9] = (g_boughtUnits9 * g_ports[portIndex].goodPrice[9]
                    + g_player.cargo[9] * g_goodAvgPrice[9]) / (g_player.cargo[9] + g_boughtUnits9);
            if (g_boughtUnits10 != 0)
                g_goodAvgPrice[10] = (g_boughtUnits10 * g_ports[portIndex].goodPrice[10]
                    + g_player.cargo[10] * g_goodAvgPrice[10]) / (g_player.cargo[10] + g_boughtUnits10);
            if (g_boughtUnits11 != 0)
                g_goodAvgPrice[11] = (g_boughtUnits11 * g_ports[portIndex].goodPrice[11]
                    + g_player.cargo[11] * g_goodAvgPrice[11]) / (g_player.cargo[11] + g_boughtUnits11);
            if (g_boughtUnits12 != 0)
                g_goodAvgPrice[12] = (g_boughtUnits12 * g_ports[portIndex].goodPrice[12]
                    + g_player.cargo[12] * g_goodAvgPrice[12]) / (g_player.cargo[12] + g_boughtUnits12);
            if (g_boughtUnits13 != 0)
                g_goodAvgPrice[13] = (g_boughtUnits13 * g_ports[portIndex].goodPrice[13]
                    + g_player.cargo[13] * g_goodAvgPrice[13]) / (g_player.cargo[13] + g_boughtUnits13);
            if (g_boughtUnits14 != 0)
                g_goodAvgPrice[14] = (g_boughtUnits14 * g_ports[portIndex].goodPrice[14]
                    + g_player.cargo[14] * g_goodAvgPrice[14]) / (g_player.cargo[14] + g_boughtUnits14);

            if (g_player.gold > g_tradeGold)
                g_ledgers[0].expense0Unk += labs(g_player.gold - g_tradeGold);
            else if (g_player.gold < g_tradeGold)
                g_ledgers[0].income9Unk += labs(g_player.gold - g_tradeGold);
            g_player.gold = g_tradeGold;

            g_portStock0 += g_pendingStock0Unk;
            g_pendingStock0Unk = 0;
            g_savedCargo0 += g_newCargo0;
            g_newCargo0 = 0;
            g_ports[portIndex].goodStock[0] = g_portStock0;
            g_player.cargo[0] = g_savedCargo0;

            g_portStock1 += g_pendingStock1Unk;
            g_pendingStock1Unk = 0;
            g_savedCargo1 += g_newCargo1;
            g_newCargo1 = 0;
            g_ports[portIndex].goodStock[1] = g_portStock1;
            g_player.cargo[1] = g_savedCargo1;

            g_portStock2 += g_pendingStock2Unk;
            g_pendingStock2Unk = 0;
            g_savedCargo2 += g_newCargo2;
            g_newCargo2 = 0;
            g_ports[portIndex].goodStock[2] = g_portStock2;
            g_player.cargo[2] = g_savedCargo2;

            g_portStock3 += g_pendingStock3Unk;
            g_pendingStock3Unk = 0;
            g_savedCargo3 += g_newCargo3;
            g_newCargo3 = 0;
            g_ports[portIndex].goodStock[3] = g_portStock3;
            g_player.cargo[3] = g_savedCargo3;

            g_portStock4 += g_pendingStock4Unk;
            g_pendingStock4Unk = 0;
            g_savedCargo4 += g_newCargo4;
            g_newCargo4 = 0;
            g_ports[portIndex].goodStock[4] = g_portStock4;
            g_player.cargo[4] = g_savedCargo4;

            g_portStock5 += g_pendingStock5Unk;
            g_pendingStock5Unk = 0;
            g_savedCargo5 += g_newCargo5;
            g_newCargo5 = 0;
            g_ports[portIndex].goodStock[5] = g_portStock5;
            g_player.cargo[5] = g_savedCargo5;

            g_portStock6 += g_pendingStock6Unk;
            g_pendingStock6Unk = 0;
            g_savedCargo6 += g_newCargo6;
            g_newCargo6 = 0;
            g_ports[portIndex].goodStock[6] = g_portStock6;
            g_player.cargo[6] = g_savedCargo6;

            g_portStock7 += g_pendingStock7Unk;
            g_pendingStock7Unk = 0;
            g_savedCargo7 += g_newCargo7;
            g_newCargo7 = 0;
            g_ports[portIndex].goodStock[7] = g_portStock7;
            g_player.cargo[7] = g_savedCargo7;

            g_portStock8 += g_pendingStock8Unk;
            g_pendingStock8Unk = 0;
            g_savedCargo8 += g_newCargo8;
            g_newCargo8 = 0;
            g_ports[portIndex].goodStock[8] = g_portStock8;
            g_player.cargo[8] = g_savedCargo8;

            g_portStock9 += g_pendingStock9Unk;
            g_pendingStock9Unk = 0;
            g_savedCargo9 += g_newCargo9;
            g_newCargo9 = 0;
            g_ports[portIndex].goodStock[9] = g_portStock9;
            g_player.cargo[9] = g_savedCargo9;

            g_portStock10 += g_pendingStock10Unk;
            g_pendingStock10Unk = 0;
            g_savedCargo10 += g_newCargo10;
            g_newCargo10 = 0;
            g_ports[portIndex].goodStock[10] = g_portStock10;
            g_player.cargo[10] = g_savedCargo10;

            g_portStock11 += g_pendingStock11Unk;
            g_pendingStock11Unk = 0;
            g_savedCargo11 += g_newCargo11;
            g_newCargo11 = 0;
            g_ports[portIndex].goodStock[11] = g_portStock11;
            g_player.cargo[11] = g_savedCargo11;

            g_portStock12 += g_pendingStock12Unk;
            g_pendingStock12Unk = 0;
            g_savedCargo12 += g_newCargo12;
            g_newCargo12 = 0;
            g_ports[portIndex].goodStock[12] = g_portStock12;
            g_player.cargo[12] = g_savedCargo12;

            g_portStock13 += g_pendingStock13Unk;
            g_pendingStock13Unk = 0;
            g_savedCargo13 += g_newCargo13;
            g_newCargo13 = 0;
            g_ports[portIndex].goodStock[13] = g_portStock13;
            g_player.cargo[13] = g_savedCargo13;

            g_portStock14 += g_pendingStock14Unk;
            g_pendingStock14Unk = 0;
            g_savedCargo14 += g_newCargo14;
            g_newCargo14 = 0;
            g_ports[portIndex].goodStock[14] = g_portStock14;
            g_player.cargo[14] = g_savedCargo14;

            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            ShowSurface(g_drawSurface);
        }

        /* The log page: the trading log, then the market is drawn again with its palette. */
        if (g_mouseXInt > 0xb6 && g_mouseYInt > 0xb3 && g_mouseXInt < 0xcb && g_mouseYInt < 0xbd
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            ShowTradingLogPage(0, 1);
            LoadLbm("trade007.lbm", g_sceneImage, 0);
            LoadLbm("fontred.lbm", g_seaViewImage, 0);
            LoadPaletteFile(g_palette, "fontred.pal");
            SetVgaPalette(g_palette);
            g_redFont = CreateTrimmedFont(g_seaViewImage, 0, 0xe, 10, 2, 2);
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            ShowSurface(g_drawSurface);
        }

        /* Trade quantity: 1, 5, 10, 50 in turn. */
        if (g_mouseXInt > 0x79 && g_mouseYInt > 0xa6 && g_mouseXInt < 0x8f && g_mouseYInt < 0xaf
            && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            if (g_tradeQuantity == 1)
                g_tradeQuantity = 5;
            else if (g_tradeQuantity == 5)
                g_tradeQuantity = 10;
            else if (g_tradeQuantity == 10)
                g_tradeQuantity = 50;
            else if (g_tradeQuantity == 50)
                g_tradeQuantity = 1;
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            ShowSurface(g_drawSurface);
        }

        /* A goods row: sell (left of the price column) or buy (right of it), once per unit of the quantity. */
        if (g_mouseXInt > 0xcb && g_mouseYInt > 0xf && g_mouseXInt < 0xdd && g_mouseYInt < 0xa3) {
            dirty = 1;
            good = (g_mouseYInt - 0xf) / 10;
            if (good > -1 && good < 15 && g_mouseXInt < 0xd3) {
                for (unitIndex = 0; unitIndex < g_tradeQuantity; unitIndex++)
                    TradeGoodUnit(portIndex, good, 0);
            } else if (good > -1 && good < 15 && g_mouseXInt > 0xd5) {
                for (unitIndex = 0; unitIndex < g_tradeQuantity; unitIndex++)
                    TradeGoodUnit(portIndex, good, 1);
            }
            CopySurface(g_sceneImage, g_drawSurface);
            DrawPortGoodsTable(portIndex);
            ShowSurface(g_drawSurface);
            delay(g_scrollDelay);
            delay(g_delayTable[0]);
        }
    }
    FadeOutPalette(0);
    LoadLbm("calm.lbm", g_seaViewImage, 0);
    free(g_redFont);
    memcpy(g_palette, palette, 0x300);
}

/* FUNCTION: HST 0x0001EFBF */
void DrawBankScreen(int portIndex, int unitAmount)
{
    char text[80];
    char nation[32];

    DrawPanel(0x32, 0x32, 0xc, 6, 1);
    switch (g_ports[portIndex].sizeUnk) {
    case 0:
        strcpy(nation, "Holland");
        break;
    case 1:
        strcpy(nation, "England");
        break;
    case 2:
        strcpy(nation, "Spain");
        break;
    case 3:
        strcpy(nation, "France");
        break;
    case 4:
        strcpy(nation, "Portugal");
        break;
    case 5:
        strcpy(nation, "Neutral");
        break;
    }
    sprintf(text, "%s %s", "Bank of", nation);
    DrawText(text, g_messageArea, g_drawSurface, 0x3c, 0x3c, NULL, 0);

    itoa(g_ports[portIndex].sizeLevelUnk / 2 + 5, text, 10);
    sprintf(text, "%s %d", "Interest rate:", g_ports[portIndex].sizeLevelUnk / 2 + 5);
    strcat(text, "%");
    DrawText(text, g_messageArea, g_drawSurface, 0x3c, 0x48, NULL, 0);
    DrawText("Port", g_messageArea, g_drawSurface, 0x51, 0x54, NULL, 0);
    DrawText("You", g_messageArea, g_drawSurface, 0xae, 0x54, NULL, 0);

    itoa(g_bankAccounts[g_ports[portIndex].sizeUnk].bankBalance, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x3e, 0x63, NULL, 0);
    itoa(g_player.gold, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0xa0, 0x63, NULL, 0);

    DrawSmallPanel(0x7a, 0x60, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x80, 0x66, NULL, 0);
    DrawSmallPanel(0x8a, 0x60, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x90, 0x66, NULL, 0);

    DrawSmallPanel(0x5a, 0x7b, 8, 2, 3);
    sprintf(text, "%s %d", "UNIT:", unitAmount);
    DrawText(text, g_smallFont, g_drawSurface, 0x60, 0x81, NULL, 0);
    DrawSmallPanel(0x9a, 0x7b, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xa0, 0x81, NULL, 0);
    ShowSurface(g_drawSurface);
}
