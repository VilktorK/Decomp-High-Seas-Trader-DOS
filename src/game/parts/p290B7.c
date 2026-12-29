/* Part p290B7 of the area game (unit u10B8B): the port price lists of the trading log. The original is the
 * code at 0x290B7 to 0x29EF2: the buy and sell price collection, the qsort comparison and sorts, the price list
 * screen, the trading log page switch, the port popup placement and the port name list page.
 */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x000290B7 */
void CollectPortBuyPrices(char good)
{
    int i;
    int j;

    j = 0;
    for (i = 0; i < 62; i++) {
        if (g_portInfos[i].revealed != 0) {
            g_portPrices[j].portIndex = i;
            switch (good) {
            case 0:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[0];
                break;
            case 1:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[1];
                break;
            case 2:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[2];
                break;
            case 3:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[3];
                break;
            case 4:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[4];
                break;
            case 5:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[5];
                break;
            case 6:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[6];
                break;
            case 7:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[7];
                break;
            case 8:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[8];
                break;
            case 9:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[9];
                break;
            case 10:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[10];
                break;
            case 11:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[11];
                break;
            case 12:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[12];
                break;
            case 13:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[13];
                break;
            case 14:
                g_portPrices[j].listPrice = g_ports[i].goodPrice[14];
                break;
            }
            j++;
        }
    }
}

/* FUNCTION: HST 0x000291EB */
void CollectPortSellPrices(char good)
{
    int j;
    int i;
    int port;
    int price;
    float fee;

    j = 0;
    for (i = 0; i < 62; i++) {
        if (g_portInfos[i].revealed != 0) {
            port = i;
            g_portPrices[j].portIndex = i;
            price = g_ports[i].sizeLevelUnk + 1;
            fee = price * 0.01;
            switch (good) {
            case 0:
                fee = g_ports[i].goodPrice[0] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[0] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 1:
                fee = g_ports[i].goodPrice[1] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[1] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 2:
                fee = g_ports[i].goodPrice[2] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[2] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 3:
                fee = g_ports[i].goodPrice[3] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[3] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 4:
                fee = g_ports[i].goodPrice[4] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[4] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 5:
                fee = g_ports[i].goodPrice[5] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[5] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 6:
                fee = g_ports[i].goodPrice[6] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[6] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 7:
                fee = g_ports[i].goodPrice[7] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[7] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 8:
                fee = g_ports[i].goodPrice[8] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[8] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 9:
                fee = g_ports[i].goodPrice[9] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[9] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 10:
                fee = g_ports[i].goodPrice[10] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[10] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 11:
                fee = g_ports[i].goodPrice[11] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[11] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 12:
                fee = g_ports[i].goodPrice[12] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[12] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 13:
                fee = g_ports[i].goodPrice[13] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[13] - fee;
                g_portPrices[j].listPrice = price;
                break;
            case 14:
                fee = g_ports[i].goodPrice[14] * fee;
                if (fee < 1.0)
                    fee = 1.0;
                price = g_ports[port].goodPrice[14] - fee;
                g_portPrices[j].listPrice = price;
                break;
            }
            j++;
        }
    }
}

/* FUNCTION: HST 0x000295C9 */
int ComparePortPrices(const void *first, const void *second)
{
    int firstPrice;
    int secondPrice;
    int result;

    result = 0;
    memcpy(&firstPrice, (const char *)first + 4, 4);
    memcpy(&secondPrice, (const char *)second + 4, 4);
    if (firstPrice > secondPrice)
        result = 1;
    if (firstPrice < secondPrice)
        result = -1;
    return result;
}

/* FUNCTION: HST 0x00029622 */
void SortPortsByBuyPrice(int good, int count)
{
    CollectPortBuyPrices(good);
    qsort(g_portPrices, count, sizeof(PortPrice), ComparePortPrices);
}

/* FUNCTION: HST 0x0002964D */
void SortPortsBySellPrice(int good, int count)
{
    CollectPortSellPrices(good);
    qsort(g_portPrices, count, sizeof(PortPrice), ComparePortPrices);
}

/* FUNCTION: HST 0x00029663 */
void RunPriceListScreen(void)
{
    char savedPalette[768];
    char firstRow;
    int portCount;
    int i;

    firstRow = 0;
    memcpy(savedPalette, g_palette, 768);
    LoadLbm("fontred2.lbm", g_seaViewImage, 0);
    LoadPaletteFile(g_palette, "fontred2.pal");
    g_redFont = CreateTrimmedFont(g_seaViewImage, 0, 14, 10, 2, 2);
    portCount = 0;
    for (i = 0; i < 62; i++) {
        if (g_portInfos[i].revealed != 0)
            portCount++;
    }
    if (g_sellModeUnk == 1)
        SortPortsBySellPrice(g_selectedGood, portCount);
    else
        SortPortsByBuyPrice(g_selectedGood, portCount);
    DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
    FadeInPalette(g_palette, 0);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseXInt > 92 && g_mouseYInt > 184 && g_mouseXInt < 139 && g_mouseYInt < 199) {
            DrawSmallPanel(0x5c, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x5c, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, 0, 0);
            ShowSurface(g_drawSurface);
            LoadLbm("calm.lbm", g_seaViewImage, 0);
            free(g_redFont);
            memcpy(g_palette, savedPalette, 768);
            return;
        }
        if (g_mouseXInt > 269 && g_mouseYInt > 176 && g_mouseXInt < 300 && g_mouseYInt < 191) {
            DrawSmallPanel(0x10d, 0xb0, 4, 2, 4);
            DrawTextInColor(0x2c, "BUY", g_smallFont, g_drawSurface, 0x113, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            g_sellModeUnk = 1;
            SortPortsBySellPrice(g_selectedGood, portCount);
            DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
        }
        if (g_mouseXInt > 237 && g_mouseYInt > 176 && g_mouseXInt < 268 && g_mouseYInt < 191) {
            DrawSmallPanel(0xed, 0xb0, 4, 2, 4);
            DrawTextInColor(0x2c, "SELL", g_smallFont, g_drawSurface, 0xf3, 0xb6, 0, 0);
            ShowSurface(g_drawSurface);
            g_sellModeUnk = 0;
            SortPortsByBuyPrice(g_selectedGood, portCount);
            DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
        }
        if (g_mouseXInt > 238 && g_mouseYInt > 20 && g_mouseXInt < 308 && g_mouseYInt < 169) {
            g_selectedGood = (g_mouseYInt - 20) / 10;
            if (g_sellModeUnk == 0)
                SortPortsByBuyPrice(g_selectedGood, portCount);
            else
                SortPortsBySellPrice(g_selectedGood, portCount);
            DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
        }
        if (g_mouseXInt > 44 && g_mouseYInt > 184 && g_mouseXInt < 92 && g_mouseYInt < 199 && firstRow > 9) {
            DrawSmallPanel(0x2c, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x2c, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, 0, 0);
            PlaySoundEffect(0x15);
            ShowSurface(g_drawSurface);
            firstRow -= 10;
            DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
        }
        if (g_mouseXInt > 140 && g_mouseYInt > 184 && g_mouseXInt < 188 && g_mouseYInt < 199 && firstRow +
            10 <= portCount) {
            DrawSmallPanel(0x8c, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x8c, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, 0, 0);
            PlaySoundEffect(0x15);
            ShowSurface(g_drawSurface);
            firstRow += 10;
            DrawMarketScreen(g_sellModeUnk, g_selectedGood, firstRow, portCount);
        }
    }
}

/* FUNCTION: HST 0x00029D0A */
void ShowTradingLogPage(char page, char skipCabin)
{
    FadeOutPalette(0);
    LoadPaletteFile(g_palette, "cabin.pal");
    if (page == 0) {
        LoadLbm("ebook.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "blupal.pal");
        RunPriceListScreen();
    }
    if (page == 1) {
        LoadLbm("ebook.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "yelpal.pal");
        RunJournalScreen();
    }
    if (page == 2) {
        LoadLbm("wbook.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "redpal.pal");
        RunEventsLogScreen();
    }
    if (page == 3) {
        LoadLbm("wbook.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "whtpal.pal");
        RunCrewLogScreen();
    }
    if (page == 4) {
        LoadLbm("wbook.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "grnpal.pal");
        RunRecordsScreen();
    }
    if (skipCabin == 0) {
        LoadLbm("cabin.lbm", g_sceneImage, 0);
        LoadPaletteFile(g_palette, "cabin.pal");
        CopySurfaceRectTransparent(g_panelImageUnk, g_player.rank << 5, 0, 32, 29, g_sceneImage, 132, 52);
        CopySurface(g_sceneImage, g_drawSurface);
        DrawLogMenu();
        ShowSurface(g_drawSurface);
    }
}

/* FUNCTION: HST 0x00029E7A */
void PlacePortPopup(int portIndex)
{
    int x;
    int y;

    g_selectedPort = portIndex;
    x = g_portInfos[portIndex].mapX - 98;
    y = g_portInfos[portIndex].mapY - 83;
    if (x < 0)
        x = 0;
    if (y < 0)
        y = 0;
    if (x + 196 > 996)
        x -= x + 196 - 996;
    if (y + 200 > 450)
        y -= y + 200 - 450;
    g_seaViewX = x;
    g_seaViewY = y;
}

/* FUNCTION: HST 0x00029EF2 */
void DrawPortListPage(int firstIndex, char *entries, int count)
{
    int index;
    int i;
    int first;
    int total;
    char *list;

    index = firstIndex;
    list = entries;
    total = count;
    i = 0;
    first = firstIndex;
    CopySurface(g_sceneImage, g_drawSurface);
    do {
        char *text;

        text = list + index * 24;
        if (*text == 0)
            break;
        DrawText(text, g_textFont, g_drawSurface, 20, 10 + i * 10, 0, 0);
        index++;
        i++;
    } while (i != 15);
    i = 0;
    do {
        if (list[index * 24] == 0)
            break;
        DrawText(list + index * 24, g_textFont, g_drawSurface, 160, 10 + i * 10, 0, 0);
        index++;
        i++;
    } while (i != 15);
    DrawSmallPanel(0x77, 0xa5, 10, 2, 1);
    DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x95, 0xab, 0, 0);
    if (first > 0) {
        DrawSmallPanel(0x47, 0xa5, 6, 2, 1);
        DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x57, 0xab, 0, 0);
    }
    if (first + 30 < total) {
        DrawSmallPanel(0xc7, 0xa5, 6, 2, 1);
        DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xd7, 0xab, 0, 0);
    }
    ShowSurface(g_drawSurface);
}
