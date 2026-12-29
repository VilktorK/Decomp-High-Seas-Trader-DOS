/* Part p278F3 of the area game: the market page (DrawMarketScreen), the good name and the mode in the header,
 * the page number, the current port row, the aboard-ship row, the 15 good names, the ports of the page and the
 * buttons. The original is the code at 0x278F3 (6021 bytes), unit u10B8B.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* One good of the current port: the stock and the price as text, then the price less the fee of the port's size
 * level (goodPrice * ((sizeLevel + 1) * 0.01), at least 1). */
#define CURRENT_PORT_GOOD(k)                                                              \
    case k:                                                                               \
        itoa(g_ports[g_currentPort].goodStock[k], pageText, 10);                          \
        itoa(g_ports[g_currentPort].goodPrice[k], priceText, 10);                         \
        factor = (g_ports[g_currentPort].sizeLevelUnk + 1) * 0.01;                        \
        factor = g_ports[g_currentPort].goodPrice[k] * factor;                            \
        if (factor < 1.0)                                                                 \
            factor = 1.0;                                                                 \
        itoa((int)(g_ports[g_currentPort].goodPrice[k] - factor), text, 10);              \
        break

/* One good of a port of the page: the same, with the factor of the port's size level. */
#define PORT_GOOD(k)                                                                      \
    case k:                                                                               \
        itoa(g_ports[port].goodStock[k], pageText, 10);                                   \
        itoa(g_ports[port].goodPrice[k], priceText, 10);                                  \
        factor = g_ports[port].goodPrice[k] * factor;                                     \
        if (factor < 1.0)                                                                 \
            factor = 1.0;                                                                 \
        itoa((int)(g_ports[port].goodPrice[k] - factor), text, 10);                       \
        break

/* FUNCTION: HST 0x000278F3 */
void DrawMarketScreen(char isSelling, char goodIndex, char firstRow, int portCount)
{
    float factor;
    int rowY;
    int i;
    int port;
    char priceText[8];
    char pageText[8];
    char goodName[20];
    char text[60];

    rowY = 0x46;
    CopySurface(g_sceneImage, g_drawSurface);
    DrawText("Port Name", g_textFont, g_drawSurface, 0x17, 0x38, NULL, 0);
    DrawText("At Port", g_textFont, g_drawSurface, 0x64, 0x38, NULL, 0);
    DrawText("Buy", g_textFont, g_drawSurface, 0x98, 0x38, NULL, 0);
    DrawText("Sell", g_textFont, g_drawSurface, 0xb3, 0x38, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 0x22, 0x18, 0xc8, 0x18, 0x20, NULL);
    DrawSurfaceLine(g_drawSurface, 0x22, 0x41, 0xc8, 0x41, 0x20, NULL);
    DrawPanel(0xe5, 8, 5, 0xc, 1);
    if (isSelling == 0) {
        DrawSmallPanel(0xed, 0xb0, 4, 2, 4);
        DrawText("BUY", g_smallFont, g_drawSurface, 0xf3, 0xb6, NULL, 0);
        DrawSmallPanel(0x10d, 0xb0, 4, 2, 3);
    } else {
        DrawSmallPanel(0xed, 0xb0, 4, 2, 3);
        DrawText("BUY", g_smallFont, g_drawSurface, 0xf3, 0xb6, NULL, 0);
        DrawSmallPanel(0x10d, 0xb0, 4, 2, 4);
    }
    DrawText("SELL", g_smallFont, g_drawSurface, 0x113, 0xb6, NULL, 0);
    if (isSelling == 1)
        strcpy(text, "Selling");
    else
        strcpy(text, "Buying");
    /* These two spaces are never shown: the page number below overwrites them. */
    strcpy(pageText, "  ");
    CopyGoodName(goodName, goodIndex);
    strcat(text, goodName);
    DrawText(text, g_textFont, g_drawSurface, 0x1c, 0xd, NULL, 0);
    sprintf(pageText, "%s %d", "Page", firstRow / 10 + 1);
    DrawText(pageText, g_textFont, g_drawSurface, 0x96, 0xd, NULL, 0);
    if (g_currentPort != -1) {
        DrawText(g_ports[g_currentPort].name, g_textFont, g_drawSurface, 0x16, 0x20, NULL, 0);
        switch (goodIndex) {
        CURRENT_PORT_GOOD(0);
        CURRENT_PORT_GOOD(1);
        CURRENT_PORT_GOOD(2);
        CURRENT_PORT_GOOD(3);
        CURRENT_PORT_GOOD(4);
        CURRENT_PORT_GOOD(5);
        CURRENT_PORT_GOOD(6);
        CURRENT_PORT_GOOD(7);
        CURRENT_PORT_GOOD(8);
        CURRENT_PORT_GOOD(9);
        CURRENT_PORT_GOOD(10);
        CURRENT_PORT_GOOD(11);
        CURRENT_PORT_GOOD(12);
        CURRENT_PORT_GOOD(13);
        CURRENT_PORT_GOOD(14);
        }
        DrawText(pageText, g_textFont, g_drawSurface, 0x78, 0x20, NULL, 0);
        DrawText(priceText, g_textFont, g_drawSurface, 0x98, 0x20, NULL, 0);
        DrawText(text, g_textFont, g_drawSurface, 0xb4, 0x20, NULL, 0);
    }
    switch (goodIndex) {
    case 0:
        itoa(g_player.cargo[0], text, 10);
        itoa(g_goodAvgPrice[0], goodName, 10);
        break;
    case 1:
        itoa(g_player.cargo[1], text, 10);
        itoa(g_goodAvgPrice[1], goodName, 10);
        break;
    case 2:
        itoa(g_player.cargo[2], text, 10);
        itoa(g_goodAvgPrice[2], goodName, 10);
        break;
    case 3:
        itoa(g_player.cargo[3], text, 10);
        itoa(g_goodAvgPrice[3], goodName, 10);
        break;
    case 4:
        itoa(g_player.cargo[4], text, 10);
        itoa(g_goodAvgPrice[4], goodName, 10);
        break;
    case 5:
        itoa(g_player.cargo[5], text, 10);
        itoa(g_goodAvgPrice[5], goodName, 10);
        break;
    case 6:
        itoa(g_player.cargo[6], text, 10);
        itoa(g_goodAvgPrice[6], goodName, 10);
        break;
    case 7:
        itoa(g_player.cargo[7], text, 10);
        itoa(g_goodAvgPrice[7], goodName, 10);
        break;
    case 8:
        itoa(g_player.cargo[8], text, 10);
        itoa(g_goodAvgPrice[8], goodName, 10);
        break;
    case 9:
        itoa(g_player.cargo[9], text, 10);
        itoa(g_goodAvgPrice[9], goodName, 10);
        break;
    case 10:
        itoa(g_player.cargo[10], text, 10);
        itoa(g_goodAvgPrice[10], goodName, 10);
        break;
    case 11:
        itoa(g_player.cargo[11], text, 10);
        itoa(g_goodAvgPrice[11], goodName, 10);
        break;
    case 12:
        itoa(g_player.cargo[12], text, 10);
        itoa(g_goodAvgPrice[12], goodName, 10);
        break;
    case 13:
        itoa(g_player.cargo[13], text, 10);
        itoa(g_goodAvgPrice[13], goodName, 10);
        break;
    case 14:
        itoa(g_player.cargo[14], text, 10);
        itoa(g_goodAvgPrice[14], goodName, 10);
        break;
    }
    DrawText("Aboard Ship", g_textFont, g_drawSurface, 0x16, 0x2a, NULL, 0);
    DrawText(text, g_textFont, g_drawSurface, 0x78, 0x2a, NULL, 0);
    if (atol(text) > 0)
        DrawText(goodName, g_textFont, g_drawSurface, 0x98, 0x2a, NULL, 0);
    for (i = 0; i < 15; i++) {
        CopyGoodName(goodName, i);
        DrawText(goodName, g_messageArea, g_drawSurface, 0xee, i * 10 + 0x14, NULL, 0);
        if (i == goodIndex)
            DrawSurfaceRectOutline(g_drawSurface, 0xed, i * 10 + 0x13, 0x12c, i * 10 + 0x1d, 0xff, NULL);
    }
    for (i = firstRow; i < firstRow + 10; i++) {
        if (i >= portCount)
            break;
        port = g_portPrices[i].portIndex;
        factor = (g_ports[port].sizeLevelUnk + 1.0) * 0.01;
        switch (goodIndex) {
        PORT_GOOD(0);
        PORT_GOOD(1);
        PORT_GOOD(2);
        PORT_GOOD(3);
        PORT_GOOD(4);
        PORT_GOOD(5);
        PORT_GOOD(6);
        PORT_GOOD(7);
        PORT_GOOD(8);
        PORT_GOOD(9);
        PORT_GOOD(10);
        PORT_GOOD(11);
        PORT_GOOD(12);
        PORT_GOOD(13);
        PORT_GOOD(14);
        }
        if (GetNationRelation(g_player.nation, g_ports[port].sizeUnk) == 1)
            DrawText(g_ports[port].name, g_redFont, g_drawSurface, 0x17, rowY, NULL, 0);
        else
            DrawText(g_ports[port].name, g_textFont, g_drawSurface, 0x17, rowY, NULL, 0);
        DrawText(pageText, g_textFont, g_drawSurface, 0x78, rowY, NULL, 0);
        DrawText(text, g_textFont, g_drawSurface, 0xb4, rowY, NULL, 0);
        DrawText(priceText, g_textFont, g_drawSurface, 0x98, rowY, NULL, 0);
        rowY = rowY + 10;
    }
    DrawSmallPanel(0x5c, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, NULL, 0);
    if (firstRow > 9) {
        DrawSmallPanel(0x2c, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, NULL, 0);
    }
    if (firstRow + 10 < portCount) {
        DrawSmallPanel(0x8c, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}
