/* Part p48650 of the area game (unit u3EB51): the shipyard. ViewShipOffer shows the outfit of one offer,
 * DrawShipOfferList draws the BUY SHIP list, DrawCommissionPriceList and DrawCommissionConfirm draw the
 * commission price list and its confirm panel, and TryCommissionShip places the order. The original is the
 * code at 0x48650 to 0x4956A + 173 bytes, with the six-entry jump table of DrawShipOfferList in front of it.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>

#include "hst.h"

/* FUNCTION: HST 0x00048650 */
void ViewShipOffer(int offerIndex)
{
    FadeOutPalette(0);
    LoadLbm("outfit.lbm", g_sceneImage, NULL);
    LoadLbm("rep_key1.lbm", g_panelImageUnk, NULL);
    LoadPaletteFile(g_palette, "outfit.pal");
    if (g_shipPicture0 != NULL)
        free(g_shipPicture0);
    if (g_shipPicture1 != NULL)
        free(g_shipPicture1);
    if (g_shipPicture2 != NULL)
        free(g_shipPicture2);
    g_shipPicture0 = LoadPartialLbm("outfit1.lbm", 0x82, NULL);
    g_shipPicture1 = LoadPartialLbm("outfit2.lbm", 0x82, NULL);
    g_shipPicture2 = LoadPartialLbm("outfit3.lbm", 0x82, NULL);
    g_boardImage = LoadPartialLbm("outfit4.lbm", 0x82, NULL);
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
    CopySurface(g_sceneImage, g_drawSurface);
    g_mouseXInt = 0;
    do {
        g_outfit.upperHull[g_mouseXInt] = g_shipOffers[offerIndex].sectorHitUnk[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 12);
    g_mouseXInt = 0;
    do {
        g_outfit.lowerHull[g_mouseXInt] = g_shipOffers[offerIndex].sectorWearUnk[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 12);
    g_mouseXInt = 0;
    do {
        g_outfit.sails[g_mouseXInt] = g_shipOffers[offerIndex].conditionUnk[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 3);
    g_mouseXInt = 0;
    do {
        g_outfit.masts[g_mouseXInt] = (g_shipOffers[offerIndex].conditionUnk + 3)[g_mouseXInt];
        g_mouseXInt = g_mouseXInt + 1;
    } while (g_mouseXInt < 3);
    for (g_mouseXInt = 0; g_mouseXInt < 8; g_mouseXInt++)
        g_outfit.cannon[g_mouseXInt] = 0;
    DrawShipClassPanel(g_shipOffers[offerIndex].shipType);
    DrawSectionInfo();
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld != 0 && g_mouseXInt < 0xa0) {
            if (g_mouseXInt <= 0x3a || g_mouseYInt <= 0x5a || g_mouseXInt >= 0x6a)
                continue;
            if (g_mouseYInt < 0x6a)
                break;
            continue;
        }
        if (g_mouseLeftHeld != 0 && g_mouseXInt > 0xa0) {
            WaitForOutfitClick(0);
            DrawSectionInfo();
        }
    }
    DrawSmallPanel(0x3a, 0x5a, 6, 2, 4);
    DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x40, 0x60, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x3a, 0x5a, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x40, 0x60, NULL, 0);
    ShowSurface(g_drawSurface);
    FadeOutPalette(0);
    ReloadShipScreenGraphics();
}

/* FUNCTION: HST 0x00048AF1 */
void DrawShipOfferList(int port)
{
    char text[20];
    int i;
    int rating;
    unsigned char type;

    DrawPanel(0, 0, 0x14, 8, 1);
    DrawText("Buy", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("View", g_messageArea, g_drawSurface, 0x28, 10, NULL, 0);
    DrawText("Type", g_messageArea, g_drawSurface, 0x4b, 10, NULL, 0);
    DrawText("Damage", g_messageArea, g_drawSurface, 0xa5, 10, NULL, 0);
    DrawText("Cost", g_messageArea, g_drawSurface, 0xfa, 10, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 10, 0x14, 0x136, 0x14, 0xff, NULL);
    for (i = 0; i < g_shipOfferCount; i++) {
        DrawSmallPanel(0xf, (i << 4) + 0x1a, 2, 2, 3);
        DrawSmallPanel(0x2d, (i << 4) + 0x1a, 2, 2, 3);
        type = g_shipOffers[i].shipType;
        switch (type) {
        case 0:
            DrawText("Fluyt", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        case 1:
            DrawText("Corvette", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        case 2:
            DrawText("Merchant", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        case 3:
            DrawText("Frigate", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        case 4:
            DrawText("East Indiaman", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        case 5:
            DrawText("Fourth-Rate", g_messageArea, g_drawSurface, 0x4b, (i << 4) + 0x1e, NULL, 0);
            break;
        }
        rating = g_shipOffers[i].ratingUnk;
        if (rating < 11)
            DrawText("Negligible", g_messageArea, g_drawSurface, 0xa5, (i << 4) + 0x1e, NULL, 0);
        else if (rating < 41)
            DrawText("Light", g_messageArea, g_drawSurface, 0xa5, (i << 4) + 0x1e, NULL, 0);
        else if (rating < 71)
            DrawText("Moderate", g_messageArea, g_drawSurface, 0xa5, (i << 4) + 0x1e, NULL, 0);
        else
            DrawText("Heavy", g_messageArea, g_drawSurface, 0xa5, (i << 4) + 0x1e, NULL, 0);
        itoa(g_shipOffers[i].price, text, 10);
        DrawText(text, g_messageArea, g_drawSurface, 0xfa, (i << 4) + 0x1e, NULL, 0);
    }
    sprintf(text, "%s %d", "Funds:", g_player.gold);
    DrawText(text, g_messageArea, g_drawSurface, 0x7b, 0x4f, NULL, 0);
    DrawSmallPanel(0x3c, 0x5e, 0xc, 2, 3);
    DrawText("COMMISSION SHIP", g_smallFont, g_drawSurface, 0x42, 0x64, NULL, 0);
    DrawSmallPanel(0x9e, 0x5e, 0xc, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xa4, 0x64, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00048E8F */
void DrawCommissionPriceList(int port)
{
    char text[8];
    int cost;
    int sizeDiff;
    HwFloat price;
    double factor;
    int months;

    DrawPanel(0, 0, 0x14, 9, 1);
    DrawText("Buy", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("Type", g_messageArea, g_drawSurface, 0x28, 10, NULL, 0);
    DrawText("Cost", g_messageArea, g_drawSurface, 0x96, 10, NULL, 0);
    DrawText("Months", g_messageArea, g_drawSurface, 0xfa, 10, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 10, 0x14, 0x136, 0x14, 0xff, NULL);
    DrawText("Fluyt", g_messageArea, g_drawSurface, 0x28, 0x1e, NULL, 0);
    DrawText("Corvette", g_messageArea, g_drawSurface, 0x28, 0x2e, NULL, 0);
    DrawText("Merchant", g_messageArea, g_drawSurface, 0x28, 0x3e, NULL, 0);
    DrawText("Frigate", g_messageArea, g_drawSurface, 0x28, 0x4e, NULL, 0);
    DrawText("East Indiaman", g_messageArea, g_drawSurface, 0x28, 0x5e, NULL, 0);
    DrawText("Fourth-Rate", g_messageArea, g_drawSurface, 0x28, 0x6e, NULL, 0);
    sizeDiff = 10 - g_ports[port].sizeLevelUnk;
    factor = 1.0 + sizeDiff * 0.05;
    price = factor * (3000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x1e, NULL, 0);
    price = factor * (6000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x2e, NULL, 0);
    price = factor * (10000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x3e, NULL, 0);
    price = factor * (12000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x4e, NULL, 0);
    price = factor * (15000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x5e, NULL, 0);
    price = factor * (20000 * 1.1);
    cost = price;
    itoa(cost, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0x96, 0x6e, NULL, 0);
    months = 5 - g_ports[port].sizeLevelUnk / 2;
    itoa(months, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x1e, NULL, 0);
    itoa(months * 2, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x2e, NULL, 0);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x3e, NULL, 0);
    itoa(months * 3, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x4e, NULL, 0);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x5e, NULL, 0);
    itoa(months * 4, text, 10);
    DrawText(text, g_messageArea, g_drawSurface, 0xfa, 0x6e, NULL, 0);
    DrawSmallPanel(10, 0x1a, 2, 2, 3);
    DrawSmallPanel(10, 0x2a, 2, 2, 3);
    DrawSmallPanel(10, 0x3a, 2, 2, 3);
    DrawSmallPanel(10, 0x4a, 2, 2, 3);
    DrawSmallPanel(10, 0x5a, 2, 2, 3);
    DrawSmallPanel(10, 0x6a, 2, 2, 3);
    DrawSmallPanel(0x88, 0x78, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0x8e, 0x7e, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x000493FD */
void DrawCommissionConfirm(int cost, int months, char *typeName)
{
    char text[52];

    DrawPanel(0x32, 0x32, 0xe, 6, 1);
    DrawText(typeName, g_messageArea, g_drawSurface, 0x6e, 0x3c, NULL, 0);
    sprintf(text, "%s %d", "COST:", cost);
    DrawText(text, g_messageArea, g_drawSurface, 0x5a, 0x46, NULL, 0);
    sprintf(text, "%s %d %s", "Will take", months, "months to complete");
    DrawText(text, g_messageArea, g_drawSurface, 0x3c, 0x50, NULL, 0);
    DrawText("Are you sure?", g_messageArea, g_drawSurface, 0x55, 0x5a, NULL, 0);
    DrawSmallPanel(0x6a, 0x78, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x70, 0x7e, NULL, 0);
    DrawSmallPanel(0x9c, 0x78, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa2, 0x7e, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0004956A */
int TryCommissionShip(int shipType, int months, int port)
{
    if (g_shipOnOrder >= 1) {
        /* The original passes months, which CloseAnimStream does not read. */
#ifdef __WATCOMC__
        CloseAnimStream(months);
#else
        CloseAnimStream();
#endif
        LoadPortScene(port);
        DrawPanel(0, 0, 0x14, 4, 1);
        DrawText("Your first mate reminds you that you've", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
        DrawText("already commissioned a ship.", g_messageArea, g_drawSurface, 10, 0x14, NULL, 0);
        WaitForDoneButton(0x88, 0x1e);
        return 1;
    }
    g_commission.shipType = shipType;
    g_commission.port = port;
    g_commission.monthsLeft = months;
    g_shipOnOrder = 1;
    return 0;
}
