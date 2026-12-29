/* Part p4C32F of the area game: the goods table of the market screen. RunMarketScreen (p1E1B9) calls it
 * with the port it trades in. For each of the 15 goods it draws the name, the difference goodStock less
 * portStock (its absolute value, red when positive, plain when negative, nothing at zero), the sell price
 * (goodPrice less a fee of (sizeLevel + 1) per cent, at least 1), the pending stock plus portStock, the
 * goodPrice, and the units held (newCargo plus savedCargo). Then the port name, the gold, the cargo load
 * over the hold capacity and the trade quantity. The original is the code at 0x4C32F to 0x4DCF9 (unit
 * u10B8B). Its last call jumps into the epilogue of p42931 (0x42D9C), which this file holds itself.
 *
 * The 15 stock and cargo values are separate globals, not arrays, so each row is written out.
 */
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0004C32F */
void DrawPortGoodsTable(int portIndex)
{
    int i;
    int diff;
    float fee;
    int value;
    char number[12];
    char text[20];

    for (i = 0; i < 15; i++) {
        CopyGoodName(text, i);
        DrawText(text, g_textFont, g_drawSurface, 20, i * 10 + 15, NULL, 0);
    }
    itoa(g_pendingStock0Unk + g_portStock0, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 16, NULL, 0);
    itoa(g_pendingStock1Unk + g_portStock1, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 26, NULL, 0);
    itoa(g_pendingStock2Unk + g_portStock2, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 36, NULL, 0);
    itoa(g_pendingStock3Unk + g_portStock3, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 46, NULL, 0);
    itoa(g_pendingStock4Unk + g_portStock4, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 56, NULL, 0);
    itoa(g_pendingStock5Unk + g_portStock5, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 66, NULL, 0);
    itoa(g_pendingStock6Unk + g_portStock6, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 76, NULL, 0);
    itoa(g_pendingStock7Unk + g_portStock7, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 86, NULL, 0);
    itoa(g_pendingStock8Unk + g_portStock8, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 96, NULL, 0);
    itoa(g_pendingStock9Unk + g_portStock9, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 106, NULL, 0);
    itoa(g_pendingStock10Unk + g_portStock10, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 116, NULL, 0);
    itoa(g_pendingStock11Unk + g_portStock11, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 126, NULL, 0);
    itoa(g_pendingStock12Unk + g_portStock12, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 136, NULL, 0);
    itoa(g_pendingStock13Unk + g_portStock13, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 146, NULL, 0);
    itoa(g_pendingStock14Unk + g_portStock14, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 172, 156, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[0], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 16, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[1], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 26, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[2], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 36, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[3], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 46, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[4], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 56, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[5], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 66, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[6], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 76, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[7], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 86, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[8], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 96, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[9], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 106, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[10], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 116, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[11], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 126, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[12], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 136, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[13], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 146, NULL, 0);
    itoa(g_ports[portIndex].goodPrice[14], text, 10);
    DrawText(text, g_textFont, g_drawSurface, 260, 156, NULL, 0);
    itoa(g_newCargo0 + g_savedCargo0, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 16, NULL, 0);
    itoa(g_newCargo1 + g_savedCargo1, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 26, NULL, 0);
    itoa(g_newCargo2 + g_savedCargo2, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 36, NULL, 0);
    itoa(g_newCargo3 + g_savedCargo3, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 46, NULL, 0);
    itoa(g_newCargo4 + g_savedCargo4, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 56, NULL, 0);
    itoa(g_newCargo5 + g_savedCargo5, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 66, NULL, 0);
    itoa(g_newCargo6 + g_savedCargo6, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 76, NULL, 0);
    itoa(g_newCargo7 + g_savedCargo7, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 86, NULL, 0);
    itoa(g_newCargo8 + g_savedCargo8, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 96, NULL, 0);
    itoa(g_newCargo9 + g_savedCargo9, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 106, NULL, 0);
    itoa(g_newCargo10 + g_savedCargo10, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 116, NULL, 0);
    itoa(g_newCargo11 + g_savedCargo11, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 126, NULL, 0);
    itoa(g_newCargo12 + g_savedCargo12, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 136, NULL, 0);
    itoa(g_newCargo13 + g_savedCargo13, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 146, NULL, 0);
    itoa(g_newCargo14 + g_savedCargo14, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 225, 156, NULL, 0);
    /* The sell price of each good: value holds the fee in per cent (sizeLevel + 1) first, then the price shown.
     * The fee is goodPrice * value * 0.01 as a float, at least 1, and the shown price is goodPrice - fee. */
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[0] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[0] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 16, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[1] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[1] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 26, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[2] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[2] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 36, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[3] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[3] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 46, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[4] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[4] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 56, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[5] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[5] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 66, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[6] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[6] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 76, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[7] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[7] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 86, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[8] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[8] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 96, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[9] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[9] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 106, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[10] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[10] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 116, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[11] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[11] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 126, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[12] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[12] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 136, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[13] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[13] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 146, NULL, 0);
    value = g_ports[portIndex].sizeLevelUnk + 1;
    fee = value * 0.01;
    fee = g_ports[portIndex].goodPrice[14] * fee;
    if (fee < 1.0)
        fee = 1.0;
    value = g_ports[portIndex].goodPrice[14] - fee;
    itoa(value, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 130, 156, NULL, 0);
    /* The stock difference of each good: its absolute value, red when goodStock is above portStock. */
    diff = g_ports[portIndex].goodStock[0] - g_portStock0;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 16, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 16, NULL, 0);
    diff = g_ports[portIndex].goodStock[1] - g_portStock1;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 26, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 26, NULL, 0);
    diff = g_ports[portIndex].goodStock[2] - g_portStock2;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 36, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 36, NULL, 0);
    diff = g_ports[portIndex].goodStock[3] - g_portStock3;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 46, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 46, NULL, 0);
    diff = g_ports[portIndex].goodStock[4] - g_portStock4;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 56, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 56, NULL, 0);
    diff = g_ports[portIndex].goodStock[5] - g_portStock5;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 66, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 66, NULL, 0);
    diff = g_ports[portIndex].goodStock[6] - g_portStock6;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 76, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 76, NULL, 0);
    diff = g_ports[portIndex].goodStock[7] - g_portStock7;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 86, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 86, NULL, 0);
    diff = g_ports[portIndex].goodStock[8] - g_portStock8;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 96, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 96, NULL, 0);
    diff = g_ports[portIndex].goodStock[9] - g_portStock9;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 106, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 106, NULL, 0);
    diff = g_ports[portIndex].goodStock[10] - g_portStock10;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 116, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 116, NULL, 0);
    diff = g_ports[portIndex].goodStock[11] - g_portStock11;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 126, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 126, NULL, 0);
    diff = g_ports[portIndex].goodStock[12] - g_portStock12;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 136, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 136, NULL, 0);
    diff = g_ports[portIndex].goodStock[13] - g_portStock13;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 146, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 146, NULL, 0);
    diff = g_ports[portIndex].goodStock[14] - g_portStock14;
    itoa(labs(diff), text, 10);
    if (diff < 0)
        DrawText(text, g_textFont, g_drawSurface, 92, 156, NULL, 0);
    if (diff > 0)
        DrawText(text, g_redFont, g_drawSurface, 92, 156, NULL, 0);
    DrawText(g_ports[portIndex].name, g_textFont, g_drawSurface, 14, 180, NULL, 0);
    itoa(g_tradeGold, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 46, 168, NULL, 0);
    value = g_player.cargoLoad;
    itoa(value, text, 10);
    strcat(text, "/");
    itoa(g_player.cargoCapacity, number, 10);
    strcat(text, number);
    DrawText(text, g_textFont, g_drawSurface, 262, 168, NULL, 0);
    itoa(g_tradeQuantity, text, 10);
    DrawText(text, g_textFont, g_drawSurface, 150, 166, NULL, 0);
}
