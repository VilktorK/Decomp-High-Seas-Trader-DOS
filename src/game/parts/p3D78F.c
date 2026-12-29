/* Part p3D78F of the area game (original file u3258B): the tavern's painting offer (ShowArtOffer and
 * OfferArtFromPerson), the tavern scene (DrawTavernScene) and the estate offer (OfferEstate). The original is the
 * code at 0x3D78F to 0x3E964 (0x3E965 is data of p3EB51).
 */
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* OfferArtFromPerson and OfferEstate take two arguments: the first, in EAX, is never read (the callers set EAX from
 * ESI, which is RunTavernScreen's portIndex), and the second is read in DL. */
#include "hst.h"

/* FUNCTION: HST 0x0003D78F */
void ShowArtOffer(char artIndex, int price)
{
    char lines[4][52];
    char priceText[9];
    int i;

    priceText[8] = artIndex;
    sprintf(priceText, "%d", price);
    g_saveFile = fopen("art.txt", "rt");
    for (i = 0; i < priceText[8]; i++) {
        fgets(lines[0], 50, g_saveFile);
        fgets(lines[3], 50, g_saveFile);
        fgets(lines[2], 50, g_saveFile);
        fgets(lines[1], 50, g_saveFile);
    }
    fgets(lines[0], 50, g_saveFile);
    fgets(lines[3], 50, g_saveFile);
    fgets(lines[2], 50, g_saveFile);
    fgets(lines[1], 50, g_saveFile);
    fclose(g_saveFile);
    i = 0;
    do {
        if (lines[0][i] == '#') {
            lines[0][i] = priceText[0];
            i++;
            lines[0][i] = priceText[1];
            i++;
            lines[0][i] = priceText[2];
            i++;
            lines[0][i] = priceText[3];
            i++;
            lines[0][i] = priceText[4];
            i++;
        }
        i++;
    } while (i < 50);
    i = 0;
    do {
        if (lines[3][i] == '#') {
            lines[3][i] = priceText[0];
            i++;
            lines[3][i] = priceText[1];
            i++;
            lines[3][i] = priceText[2];
            i++;
            lines[3][i] = priceText[3];
            i++;
            lines[3][i] = priceText[4];
            i++;
        }
        i++;
    } while (i < 50);
    i = 0;
    do {
        if (lines[2][i] == '#') {
            lines[2][i] = priceText[0];
            i++;
            lines[2][i] = priceText[1];
            i++;
            lines[2][i] = priceText[2];
            i++;
            lines[2][i] = priceText[3];
            i++;
            lines[2][i] = priceText[4];
            i++;
        }
        i++;
    } while (i < 50);
    i = 0;
    do {
        if (lines[1][i] == '#') {
            lines[1][i] = priceText[0];
            i++;
            lines[1][i] = priceText[1];
            i++;
            lines[1][i] = priceText[2];
            i++;
            lines[1][i] = priceText[3];
            i++;
            lines[1][i] = priceText[4];
            i++;
        }
        i++;
    } while (i < 50);
    DrawPanel(0, 0, 20, 6, 1);
    DrawText(lines[0], g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText(lines[3], g_messageArea, g_drawSurface, 10, 20, 0, 0);
    DrawText(lines[2], g_messageArea, g_drawSurface, 10, 30, 0, 0);
    DrawText(lines[1], g_messageArea, g_drawSurface, 10, 40, 0, 0);
    DrawSmallPanel(0x70, 0x3c, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x42, 0, 0);
    DrawSmallPanel(0xa0, 0x3c, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x42, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003DB07 */
int OfferArtFromPerson(int portIndexUnk, char personIndex)
{
    char offerClip[16];
    char answerClip[16];
    unsigned char variant;
    int bought;

    /* The clip names get their first letter only, and strcat adds to what the stack holds behind it: a zero byte, the top
     * of a small number that an earlier call left there (measured at 0x3DBBA: 67 00 00 00). */
    HW_LEFT(answerClip[1], 0);
    HW_LEFT(offerClip[1], 0);
    bought = 0;
    switch (g_tavernPeople[personIndex].kind) {
    case 0:
        answerClip[0] = offerClip[0] = 'h';
        variant = g_tavernPeople[1].variantUnk - 3;
        break;
    case 1:
        answerClip[0] = offerClip[0] = 'j';
        variant = g_tavernPeople[2].variantUnk - 6;
        break;
    case 2:
        answerClip[0] = offerClip[0] = 'k';
        variant = g_tavernPeople[3].variantUnk - 9;
        break;
    case 3:
        answerClip[0] = offerClip[0] = 'l';
        variant = g_tavernPeople[4].variantUnk - 12;
        break;
    case 4:
        answerClip[0] = offerClip[0] = 'g';
        variant = g_tavernPeople[0].variantUnk;
        break;
    case 5:
        answerClip[0] = offerClip[0] = 'm';
        variant = g_tavernPeople[5].variantUnk - 15;
        break;
    }
    ShowArtOffer(g_tavernPeople[personIndex].variantUnk, g_artPrice);
    switch (variant) {
    case 0:
        strcat(offerClip, "03.raw");
        break;
    case 1:
        strcat(offerClip, "04.raw");
        break;
    case 2:
        strcat(offerClip, "05.raw");
        break;
    }
    PlayDigiClip(offerClip, -1);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x3c && g_mouseXInt < 0xd0 && g_mouseYInt < 0x4c && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xa0, 0x3c, 6, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa6, 0x42, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x3c, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x42, 0, 0);
            ShowSurface(g_drawSurface);
            break;
        }
        if (g_mouseXInt > 0x70 && g_mouseYInt > 0x3c && g_mouseXInt < 0xa0 && g_mouseYInt < 0x4c && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x70, 0x3c, 6, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x76, 0x42, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x70, 0x3c, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x42, 0, 0);
            ShowSurface(g_drawSurface);
            if (g_player.gold < g_artPrice) {
                DrawPanel(0, 0, 20, 4, 1);
                DrawText("I'm sorry, but you don't have enough gold.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("Perhaps another time.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                strcat(answerClip, "01.raw");
                PlayDigiClip(answerClip, -1);
                WaitForDoneButton(0x78, 0x28);
                CloseSoundStream();
            } else {
                DrawPanel(0, 0, 20, 5, 1);
                DrawText("This will make a wonderful addition to your", g_messageArea, g_drawSurface, 10, 10, 0, 0);
                DrawText("collection. Your standing among the elite", g_messageArea, g_drawSurface, 10, 20, 0, 0);
                DrawText("is sure to rise.", g_messageArea, g_drawSurface, 10, 30, 0, 0);
                strcat(answerClip, "02.raw");
                PlayDigiClip(answerClip, -1);
                WaitForDoneButton(0x78, 0x32);
                CloseSoundStream();
                g_player.gold -= g_artPrice;
                g_player.ownedArt[g_player.ownedArtCount] = g_tavernPeople[personIndex].variantUnk;
                g_player.ownedArtCount++;
                g_tavernPeople[personIndex].portIndex = -1;
                bought = 1;
                g_ledgers[0].expense8Unk += g_artPrice;
            }
            break;
        }
        g_buttonHeld = 1;
    }
    return bought;
}

/* FUNCTION: HST 0x0003DFFF */
void DrawTavernScene(char personIndex)
{
    CopySurface(g_sceneImage, g_drawSurface);
    if (g_tavernOption2Unk != 0)
        CopySurfaceRectTransparent(g_personImage1Unk, 0x81, 0, 0x49, 0x60, g_drawSurface, 0xf8, 0x59);
    if (g_tavernOption1Unk != 0)
        CopySurfaceRectTransparent(g_personImage2Unk, 0x7e, 0, 0x26, 0x37, g_drawSurface, 0xdc, 0x4f);
    if (g_tavernOption0Unk != 0)
        CopySurfaceRectTransparent(g_personImage2Unk, 0x3f, 0, 0x26, 0x57, g_drawSurface, 0x76, 0x45);
    if (personIndex > -1) {
        switch (g_tavernPeople[personIndex].kind) {
        case 0:
            CopySurfaceRectTransparent(g_personImage4Unk, 0xcb, 2, 0x63, 0x5c, g_drawSurface, 0x81, 0x59);
            break;
        case 1:
            CopySurfaceRectTransparent(g_personImage4Unk, 7, 0x6c, 0x54, 0x54, g_drawSurface, 0x7f, 0x48);
            break;
        case 2:
            CopySurfaceRectTransparent(g_personImage4Unk, 0xde, 0x5e, 0x4e, 0x67, g_drawSurface, 0x7f, 0x50);
            break;
        case 3:
            CopySurfaceRectTransparent(g_personImage4Unk, 0x63, 0x67, 0x74, 0x58, g_drawSurface, 0x75, 0x55);
            break;
        case 4:
            CopySurfaceRectTransparent(g_personImage3Unk, 0x8e, 0x62, 0x50, 0x65, g_drawSurface, 0x88, 0x54);
            break;
        case 5:
            CopySurfaceRectTransparent(g_personImage1Unk, 2, 0, 0x81, 0x6c, g_drawSurface, 0x83, 0x4e);
            break;
        }
    }
    if (g_passengerOffers[0].available != 0) {
        if (g_passengerOffers[0].kind == 0 || g_passengerOffers[0].kind == 1) {
            if (g_passengerOffers[0].tag3Unk == 0)
                CopySurfaceRectTransparent(g_personImage2Unk, 0, 0, 0x3f, 0x94, g_drawSurface, 0, 0x33);
            else
                CopySurfaceRectTransparent(g_personImage3Unk, 0, 0, 0x3b, 0x93, g_drawSurface, 0, 0x33);
        } else if (g_passengerOffers[0].kind > 1 && g_passengerOffers[0].kind < 5)
            CopySurfaceRectTransparent(g_personImage3Unk, 0x40, 0, 0x42, 0x9d, g_drawSurface, 0, 0x33);
    }
    if (g_passengerOffers[1].available != 0) {
        if (g_passengerOffers[1].kind == 0 || g_passengerOffers[1].kind == 1)
            CopySurfaceRectTransparent(g_personImage3Unk, 0x8a, 0, 0x54, 0x5e, g_drawSurface, 0x82, 0x54);
        else if (g_passengerOffers[1].kind > 1 && g_passengerOffers[1].kind < 5)
            CopySurfaceRectTransparent(g_personImage4Unk, 4, 2, 0x57, 0x64, g_drawSurface, 0x76, 0x56);
    }
}

/* FUNCTION: HST 0x0003E2DC */
char OfferEstate(int portIndexUnk, char estateTier)
{
    char text[80];
    int price;

    if (estateTier == 0)
        price = g_estatePriceUnk0;
    if (estateTier == 1)
        price = g_estatePriceUnk1;
    if (estateTier == 2)
        price = g_estatePriceUnk2;
    DrawPanel(0, 0, 20, 7, 1);
    if (estateTier == 0) {
        DrawText("Captain, you look like you need a place to", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("rest between long voyages. I have an estate", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("available for you to call home, and it will", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        sprintf(text, "%s %d %s", "only cost", price, "gold.");
        DrawText(text, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        DrawText("Will you buy it?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
        PlayDigiClip("n01.raw", -1);
    } else if (estateTier == 1) {
        DrawText("I am embarrassed to mention it, but your current", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("estate hardly suits your rising status. Let me", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("correct the problem with a luxurious mansion", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        DrawText("befitting such a successful man-at-sea. And it", g_messageArea, g_drawSurface, 10, 40, 0, 0);
        sprintf(text, "%s %d %s", "only costs", price, "gold.");
        DrawText(text, g_messageArea, g_drawSurface, 10, 50, 0, 0);
        DrawText("Will you buy it?", g_messageArea, g_drawSurface, 10, 60, 0, 0);
        PlayDigiClip("n02.raw", -1);
    } else if (estateTier == 2) {
        DrawText("Captain, it is time to rise to the pinnacle of", g_messageArea, g_drawSurface, 10, 10, 0, 0);
        DrawText("your class. It is my pleasure to offer you the", g_messageArea, g_drawSurface, 10, 20, 0, 0);
        DrawText("most extravagant estate in the nation, for only", g_messageArea, g_drawSurface, 10, 30, 0, 0);
        sprintf(text, "%d %s", price, "gold.");
        DrawText(text, g_messageArea, g_drawSurface, 10, 40, 0, 0);
        DrawText("Will you buy it?", g_messageArea, g_drawSurface, 10, 50, 0, 0);
        PlayDigiClip("n03.raw", -1);
    }
    DrawSmallPanel(0x70, 0x46, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x4c, 0, 0);
    DrawSmallPanel(0xa0, 0x46, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x4c, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
            HW_IDLE();
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x46 && g_mouseXInt < 0xd0 && g_mouseYInt < 0x56 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xa0, 0x46, 6, 2, 4);
            DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa6, 0x4c, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0xa0, 0x46, 6, 2, 3);
            DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x4c, 0, 0);
            ShowSurface(g_drawSurface);
            return 0;
        }
        if (g_mouseXInt > 0x70 && g_mouseYInt > 0x46 && g_mouseXInt < 0xa0 && g_mouseYInt < 0x56 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x70, 0x46, 6, 2, 4);
            DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x76, 0x4c, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x70, 0x46, 6, 2, 3);
            DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x4c, 0, 0);
            ShowSurface(g_drawSurface);
            g_player.estateLevelUnk = estateTier + 1;
            g_player.estateTierBlockedUnk[estateTier] = 1;
            if (estateTier == 1)
                g_player.estateTierBlockedUnk[0] = 1;
            if (estateTier == 2) {
                g_player.estateTierBlockedUnk[0] = 1;
                g_player.estateTierBlockedUnk[1] = 1;
            }
            g_player.gold -= price;
            free(g_personImage1Unk);
            free(g_personImage2Unk);
            free(g_personImage3Unk);
            free(g_personImage4Unk);
            RunEstateScreen();
            g_personImage1Unk = AllocSurface();
            g_personImage2Unk = AllocSurface();
            g_personImage3Unk = AllocSurface();
            g_personImage4Unk = AllocSurface();
            LoadLbm("men1.lbm", g_personImage1Unk, 0);
            LoadLbm("men2.lbm", g_personImage2Unk, 0);
            LoadLbm("men3.lbm", g_personImage3Unk, 0);
            LoadLbm("men4.lbm", g_personImage4Unk, 0);
            return 1;
        }
        g_buttonHeld = 1;
    }
}
