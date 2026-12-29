/* Part p65EC8 of the area game (unit u623C8): the REQUEST SUPP. screen of a ship. DrawRequestPanel draws the panel,
 * RunRequestSuppliesScreen runs it, CreateSpriteSheetList cuts a picture into a list of sprite records and
 * CopyPictureRect copies a rectangle of one 320-byte picture into another. The original is the code at 0x65EC8 to
 * 0x66DC2 (the jump tables in front of the functions are part of the bytes).
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x00065EC8 */
void DrawRequestPanel(int good, int tons, int price)
{
    char text[52];

    DrawPanel(0, 0, 20, 8, 1);
    PutSprite(5, g_iconSprites, g_drawSurface, 0x55, 0x1e, NULL);
    PutSprite(4, g_iconSprites, g_drawSurface, 0x6a, 0x1e, NULL);
    PutSprite(7, g_iconSprites, g_drawSurface, 0x7f, 0x1e, NULL);
    PutSprite(1, g_iconSprites, g_drawSurface, 0x94, 0x1e, NULL);
    PutSprite(2, g_iconSprites, g_drawSurface, 0xa9, 0x1e, NULL);
    PutSprite(0, g_iconSprites, g_drawSurface, 0xbe, 0x1e, NULL);
    PutSprite(3, g_iconSprites, g_drawSurface, 0xd3, 0x1e, NULL);
    strcpy(text, "Requesting:");
    if (good != -1) {
        switch (good) {
        case 0:
            strcat(text, "Planks");
            DrawSurfaceRectOutline(g_drawSurface, 0x54, 0x1d, 0x69, 0x33, 0x2c, NULL);
            break;
        case 1:
            strcat(text, "Sailcloth");
            DrawSurfaceRectOutline(g_drawSurface, 0x69, 0x1d, 0x7e, 0x33, 0x2c, NULL);
            break;
        case 2:
            strcat(text, "Ammunition");
            DrawSurfaceRectOutline(g_drawSurface, 0x7e, 0x1d, 0x93, 0x33, 0x2c, NULL);
            break;
        case 3:
            strcat(text, "Meat");
            DrawSurfaceRectOutline(g_drawSurface, 0x93, 0x1d, 0xa8, 0x33, 0x2c, NULL);
            break;
        case 4:
            strcat(text, "Fruit");
            DrawSurfaceRectOutline(g_drawSurface, 0xa8, 0x1d, 0xbd, 0x33, 0x2c, NULL);
            break;
        case 5:
            strcat(text, "Water");
            DrawSurfaceRectOutline(g_drawSurface, 0xbd, 0x1d, 0xd2, 0x33, 0x2c, NULL);
            break;
        case 6:
            strcat(text, "Rum");
            DrawSurfaceRectOutline(g_drawSurface, 0xd2, 0x1d, 0xe6, 0x33, 0x2c, NULL);
            break;
        }
    }
    DrawText(text, g_messageArea, g_drawSurface, 0x5a, 0xa, NULL, 0);
    sprintf(text, "%s %d", "Tons:", tons);
    DrawText(text, g_messageArea, g_drawSurface, 0x70, 0x46, NULL, 0);
    sprintf(text, "%s %d", "Price:", price);
    DrawText(text, g_messageArea, g_drawSurface, 0x6a, 0x59, NULL, 0);
    DrawSmallPanel(0xcb, 0x42, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0xd1, 0x48, NULL, 0);
    DrawSmallPanel(0xdb, 0x42, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0xe1, 0x48, NULL, 0);
    DrawSmallPanel(0x70, 0x69, 6, 2, 3);
    DrawText("REQUEST", g_smallFont, g_drawSurface, 0x76, 0x6f, NULL, 0);
    DrawSmallPanel(0xa0, 0x69, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0xa6, 0x6f, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00066324 */
void RunRequestSuppliesScreen(int shipIndex)
{
    int tons;
    int unitPrice;
    int price;
    float cargoTons;
    char text[80];
    int good;
    int stock;

    good = -1;
    tons = 0;
    price = 0;
    g_boardImage = LoadPartialLbm("icons.lbm", 0x14, NULL);
    g_iconSprites = CreateSpriteList(8, g_boardImage, 0, 0x14, 0x14, 1, 0, 0);
    DrawRequestPanel(good, tons, price);
    for (;;) {
        do {
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x69 && g_mouseXInt < 0xd0 && g_mouseYInt < 0x79) {
            DrawSmallPanel(0xa0, 0x69, 6, 2, 4);
            DrawText("CANCEL", g_smallFont, g_drawSurface, 0xa6, 0x6f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x69, 6, 2, 3);
            DrawText("CANCEL", g_smallFont, g_drawSurface, 0xa6, 0x6f, NULL, 0);
            ShowSurface(g_drawSurface);
            break;
        }
        if (g_mouseXInt > 0x55 && g_mouseYInt > 0x1e && g_mouseXInt < 0xe7 && g_mouseYInt < 0x33 &&
            good == -1) {
            good = (g_mouseXInt - 0x55) / 0x15;
            switch (good) {
            case 0:
                unitPrice = 0x28;
                stock = g_ships[shipIndex].supplyUnk[1];
                break;
            case 1:
                unitPrice = 0x14;
                stock = g_ships[shipIndex].supplyUnk[0];
                break;
            case 2:
                unitPrice = 0xf;
                stock = g_ships[shipIndex].roundAmmo;
                break;
            case 3:
                unitPrice = 0x1e;
                stock = g_ships[shipIndex].supplyUnk[5];
                break;
            case 4:
                unitPrice = 0x32;
                stock = g_ships[shipIndex].supplyUnk[4];
                break;
            case 5:
                unitPrice = 10;
                stock = g_ships[shipIndex].supplyUnk[3];
                break;
            case 6:
                unitPrice = 100;
                stock = g_ships[shipIndex].supplyUnk[2];
                break;
            }
            DrawRequestPanel(good, tons, price);
        }
        if (g_mouseXInt > 0xcb && g_mouseYInt > 0x42 && g_mouseXInt < 0xdb && g_mouseYInt < 0x52 &&
            good != -1) {
            DrawSmallPanel(0xcb, 0x42, 2, 2, 4);
            DrawText("<", g_smallFont, g_drawSurface, 0xd1, 0x48, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (tons > 0)
                tons = tons - 1;
            price = tons * 1.2 * unitPrice;
            DrawRequestPanel(good, tons, price);
        }
        if (g_mouseXInt > 0xdb && g_mouseYInt > 0x42 && g_mouseXInt < 0xeb && g_mouseYInt < 0x52) {
            cargoTons = tons;
            if (g_player.cargoLoad + cargoTons < g_player.cargoCapacity && good != -1) {
                DrawSmallPanel(0xdb, 0x42, 2, 2, 4);
                DrawText(">", g_smallFont, g_drawSurface, 0xe1, 0x48, NULL, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                if (unitPrice * ((1 + cargoTons) * 1.2) <= g_player.gold)
                    tons = tons + 1;
                price = tons * 1.2 * unitPrice;
                DrawRequestPanel(good, tons, price);
            }
        }
        if (g_mouseXInt > 0x70 && g_mouseYInt > 0x69 && g_mouseXInt < 0xa0 && g_mouseYInt < 0x79 &&
            good != -1 && tons > 0) {
            DrawSmallPanel(0x70, 0x69, 6, 2, 4);
            DrawText("REQUEST", g_smallFont, g_drawSurface, 0x76, 0x6f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x70, 0x69, 6, 2, 3);
            DrawText("REQUEST", g_smallFont, g_drawSurface, 0x76, 0x6f, NULL, 0);
            ShowSurface(g_drawSurface);
            if (stock == 0) {
                CopySurface(g_telescopeImage, g_drawSurface);
                DrawPanel(0, 0, 20, 3, 1);
                DrawText("Sorry, captain, but I have nothing to spare.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                PlayDigiClip("p14.raw", g_ships[shipIndex].nation);
                WaitForDoneButton(0x88, 0x14);
                CloseSoundStream();
                CopySurface(g_telescopeImage, g_drawSurface);
                break;
            }
            if (stock < tons) {
                CopySurface(g_telescopeImage, g_drawSurface);
                DrawPanel(0, 0, 20, 4, 1);
                switch (good) {
                case 0:
                    tons = g_ships[shipIndex].supplyUnk[1];
                    price = tons * 1.2 * unitPrice;
                    break;
                case 1:
                    tons = g_ships[shipIndex].supplyUnk[0];
                    price = tons * 1.2 * unitPrice;
                    break;
                case 2:
                    tons = g_ships[shipIndex].roundAmmo;
                    price = tons * 1.2 * unitPrice;
                    break;
                case 3:
                    tons = g_ships[shipIndex].supplyUnk[5];
                    price = tons * 1.2 * unitPrice;
                    break;
                case 4:
                    tons = g_ships[shipIndex].supplyUnk[4];
                    price = tons * 1.2 * unitPrice;
                    break;
                case 5:
                    tons = g_ships[shipIndex].supplyUnk[3];
                    price = tons * 1.2 * unitPrice;
                    break;
                case 6:
                    tons = g_ships[shipIndex].supplyUnk[2];
                    price = tons * 1.2 * unitPrice;
                    break;
                }
                sprintf(text, "%s %d", "Sorry, captain, but I only have", tons);
                DrawText(text, g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                sprintf(text, "%s %d.", "to spare. I'll exchange that for", price);
                DrawText(text, g_messageArea, g_drawSurface, 10, 0x14, NULL, 0);
                PlayDigiClip("p16.raw", g_ships[shipIndex].nation);
                WaitForDoneButton(0x88, 0x1e);
                CloseSoundStream();
                switch (good) {
                case 0:
                    g_ships[shipIndex].supplyUnk[1] -= tons;
                    g_player.planks += tons * 10;
                    break;
                case 1:
                    g_ships[shipIndex].supplyUnk[0] -= tons;
                    g_player.sailcloth += tons * 10;
                    break;
                case 2:
                    g_ships[shipIndex].roundAmmo -= tons;
                    g_player.roundAmmo += tons * 50;
                    break;
                case 3:
                    g_ships[shipIndex].supplyUnk[5] -= tons;
                    g_player.meat += tons * 500;
                    break;
                case 4:
                    g_ships[shipIndex].supplyUnk[4] -= tons;
                    g_player.fruitStock += tons * 500;
                    break;
                case 5:
                    g_ships[shipIndex].supplyUnk[3] -= tons;
                    g_player.water += tons * 500;
                    break;
                case 6:
                    g_ships[shipIndex].supplyUnk[2] -= tons;
                    g_player.rum += tons * 500;
                    break;
                }
                g_player.gold -= price;
                g_ledgers[0].expense1Unk += price;
                break;
            } else {
                CopySurface(g_telescopeImage, g_drawSurface);
                DrawPanel(0, 0, 20, 3, 1);
                DrawText("Deal.", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
                PlayDigiClip("p15.raw", g_ships[shipIndex].nation);
                WaitForDoneButton(0x88, 0x14);
                CloseSoundStream();
                switch (good) {
                case 0:
                    g_ships[shipIndex].supplyUnk[1] -= tons;
                    g_player.planks += tons * 10;
                    break;
                case 1:
                    g_ships[shipIndex].supplyUnk[0] -= tons;
                    g_player.sailcloth += tons * 10;
                    break;
                case 2:
                    g_ships[shipIndex].roundAmmo -= tons;
                    g_player.roundAmmo += tons * 50;
                    break;
                case 3:
                    g_ships[shipIndex].supplyUnk[5] -= tons;
                    g_player.meat += tons * 500;
                    break;
                case 4:
                    g_ships[shipIndex].supplyUnk[4] -= tons;
                    g_player.fruitStock += tons * 500;
                    break;
                case 5:
                    g_ships[shipIndex].supplyUnk[3] -= tons;
                    g_player.water += tons * 500;
                    break;
                case 6:
                    g_ships[shipIndex].supplyUnk[2] -= tons;
                    g_player.rum += tons * 500;
                    break;
                }
                g_player.gold -= price;
                g_ledgers[0].expense1Unk += price;
                break;
            }
        }
    }
    g_player.cargoLoad = CalcTotalTons();
    UpdateRationLevels();
    free(g_boardImage);
    free(g_iconSprites);
}

/* FUNCTION: HST 0x00066C74 */
Sprite *CreateSpriteSheetList(int count, char *picture, int x, int y, int tileWidth, int tileHeight, int modeUnk,
                              int unusedUnk1, int unusedUnk2)
{
    int tileY;
    Sprite *records;
    int rowStep;
    int remaining;
    int tileX;
    char *pixels;
    int i;

    records = malloc(count * sizeof(Sprite));
    if (records == NULL)
        return NULL;
    tileX = x;
    tileY = y;
    picture = picture + ((y << 8) + (y << 6)) + x;
    rowStep = (tileHeight << 8) + (tileHeight << 6);
    remaining = 320 - x;
    pixels = picture;
    for (i = 0; i < count; i++) {
        records[i].sheetX = tileX;
        records[i].sheetY = tileY;
        records[i].width = tileWidth;
        records[i].height = tileHeight;
        records[i].transparent = modeUnk;
        records[i].countUnk = count;
        records[i].pixels = pixels;
        remaining -= tileWidth;
        if (remaining < tileWidth) {
            picture = picture + rowStep;
            pixels = picture;
            remaining = 320;
            tileX = 0;
            tileY += tileHeight;
        } else {
            pixels += tileWidth;
            tileX += tileWidth;
        }
    }
    return records;
}

/* FUNCTION: HST 0x00066D52 */
int CopyPictureRect(char *source, int sourceX, int sourceY, int width, int rows, char *dest, int destX, int destY)
{
    char *src;
    char *dst;
    int row;

    if (source == NULL || dest == NULL)
        return 1;
    src = source + sourceX + ((sourceY << 8) + (sourceY << 6));
    dst = dest + destX + ((destY << 8) + (destY << 6));
    for (row = 0; row < rows; row++) {
        memcpy(dst, src, width);
        src += 320;
        dst += 320;
    }
    return 0;
}
