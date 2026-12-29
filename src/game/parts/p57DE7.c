/* Part p57DE7 of the area game (unit u53AA1): the retirement ending (ShowEndingAndQuit), the new title
 * screens (ShowNewTitle, TryGrantNextTitle), the good names (CopyGoodName), the passengers who strand the
 * ship (DrawStrandChoices, ChooseStrandedPassengers) and the plunder gold (AwardPlunderGold). The original
 * is the code at 0x57DE7 to 0x58BBF.
 */
#include <conio.h>
#include <dos.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x00057DE7 */
void ShowEndingAndQuit(void)
{
    int estate;
    char message[80];

    estate = CalcEstate();
    FadeOutPalette(0);
    PlayMusic("win.xmi");
    HideMouseCursor();
    PlayAnimation("win.fuz", 10, 0, 0, g_drawSurface, g_telescopeImage, 1);
    FadeOutPalette(0);
    ShowMouseCursor();
    FillSurfaceRect(g_drawSurface, 0, 0, 320, 200, 0, NULL);
    DrawPanel(0, 0, 20, 6, 1);
    DrawText("Your success on the high seas brought honor", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    DrawText("once more to your family. You retire from your", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    DrawText("swashbuckling career, enjoying a hard-earned rest", g_messageArea, g_drawSurface, 10, 30, NULL, 0);
    DrawText("as Viscount in your homeland. Your estate's final", g_messageArea, g_drawSurface, 10, 40, NULL, 0);
    sprintf(message, "%s %d %s", "value is", estate, "gold. Congratulations!");
    DrawText(message, g_messageArea, g_drawSurface, 10, 50, NULL, 0);
    DrawSmallPanel(136, 60, 6, 2, 3);
    DrawText("THE END", g_smallFont, g_drawSurface, 142, 66, NULL, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(g_palette, 0);
    PlayDigiClip("pv48.raw", g_player.nation);
    do {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
    } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0 || g_mouseXInt <= 0x88 || g_mouseYInt <= 0x3c ||
             g_mouseXInt >= 0xb8 || g_mouseYInt >= 0x4c);
    DrawSmallPanel(136, 60, 6, 2, 4);
    DrawTextInColor(0x2c, "THE END", g_smallFont, g_drawSurface, 142, 66, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(136, 60, 6, 2, 3);
    DrawText("THE END", g_smallFont, g_drawSurface, 142, 66, NULL, 0);
    QuitToDos();
}

/* FUNCTION: HST 0x000580DF */
void ShowNewTitle(void)
{
    int i;
    char palette[768];

    LoadPaletteFile(palette, "title.pal");
    switch (g_player.rank) {
    case 1:
        LoadLbm("titlea.lbm", g_drawSurface, NULL);
        break;
    case 2:
        LoadLbm("titleb.lbm", g_drawSurface, NULL);
        break;
    case 3:
        LoadLbm("titlec.lbm", g_drawSurface, NULL);
        break;
    case 4:
        LoadLbm("titled.lbm", g_drawSurface, NULL);
        break;
    }
    ShowSurface(g_drawSurface);
    PlayMusic("progress.xmi");
    FadeInPalette(palette, 0);
    sleep(3);
    DrawPanel(0, 0, 20, 3, 1);
    DrawText("You have been granted a new title!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    PlayDigiClip("pv47.raw", g_player.nation);
    WaitForDoneButton(136, 20);
    CloseSoundStream();
    FadeOutPalette(0);
    g_player.daring = 0;
    g_player.honor = 0;
    g_player.scoreUnk = 0;
    g_player.nobility = 0;
    for (i = 0; i < 62; i++)
        g_player.visitedPorts[i] = -1;
    g_player.visitedPortCount = 0;
}

/* FUNCTION: HST 0x0005822F */
char TryGrantNextTitle(void)
{
    int total;
    float statMin;
    float avgMin;
    char passed;
    char artNeed;
    char estateNeed;

    total = 0;
    passed = 0;
    if (g_player.daring > 100.0f)
        g_player.daring = 100.0f;
    if (g_player.honor > 100.0f)
        g_player.honor = 100.0f;
    if (g_player.scoreUnk > 100.0f)
        g_player.scoreUnk = 100.0f;
    if (g_player.nobility > 100.0f)
        g_player.nobility = 100.0f;
    switch (g_player.rank) {
    case 0:
        statMin = 15.0f;
        avgMin = 25.0f;
        artNeed = 0;
        estateNeed = 0;
        break;
    case 1:
        statMin = 25.0f;
        avgMin = 35.0f;
        artNeed = 1;
        estateNeed = 1;
        break;
    case 2:
        statMin = 35.0f;
        avgMin = 45.0f;
        artNeed = 3;
        estateNeed = 2;
        break;
    case 3:
        statMin = 45.0f;
        avgMin = 55.0f;
        artNeed = 4;
        estateNeed = 2;
        break;
    case 4:
        statMin = 55.0f;
        avgMin = 65.0f;
        artNeed = 6;
        estateNeed = 3;
        break;
    }
    total += g_player.honor;
    total += g_player.scoreUnk;
    total += g_player.nobility;
    total += g_player.daring;
    total /= 4;
    if (total >= avgMin) {
        if (g_player.honor >= statMin)
            passed++;
        if (g_player.scoreUnk >= statMin)
            passed++;
        if (g_player.nobility >= statMin)
            passed++;
        if (artNeed <= g_player.ownedArtCount)
            passed++;
        if (estateNeed <= g_player.estateLevelUnk)
            passed++;
        if (passed == 5) {
            g_player.rank++;
            if (g_player.rank == 5) {
                ShowEndingAndQuit();
                return 1;
            }
            ShowNewTitle();
        }
    }
    return 0;
}

/* FUNCTION: HST 0x0005843F */
char *CopyGoodName(char *buffer, int good)
{
    char *dst = buffer;

    switch (good) {
    case 0:
        strcpy(dst, "Coffee");
        break;
    case 1:
        strcpy(dst, "Grain");
        break;
    case 2:
        strcpy(dst, "Sugar");
        break;
    case 3:
        strcpy(dst, "Tea");
        break;
    case 4:
        strcpy(dst, "Arms");
        break;
    case 5:
        strcpy(dst, "Cotton");
        break;
    case 6:
        strcpy(dst, "Wool");
        break;
    case 7:
        strcpy(dst, "Furs");
        break;
    case 8:
        strcpy(dst, "Ivory");
        break;
    case 9:
        strcpy(dst, "Jewelry");
        break;
    case 10:
        strcpy(dst, "Silk");
        break;
    case 11:
        strcpy(dst, "Spices");
        break;
    case 12:
        strcpy(dst, "Liquor");
        break;
    case 13:
        strcpy(dst, "Opium");
        break;
    case 14:
        strcpy(dst, "Tobacco");
        break;
    }
    return dst;
}

/* FUNCTION: HST 0x000584E6 */
void DrawStrandChoices(char *marked)
{
    char i;
    char text[49];
    char goodName[52];

    DrawPanel(0, 0, 20, 12, 1);
    DrawText("Strand which passengers?", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    for (i = 0; i < g_player.passengerCount; i++) {
        if (!marked[i])
            DrawSmallPanel(74, 48 * i + 30, 2, 2, 3);
        else
            DrawSmallPanel(74, 48 * i + 30, 2, 2, 4);
        sprintf(text, "%s %s", "Destination:", g_ports[g_passengers[i].destinationPort].name);
        DrawText(text, g_messageArea, g_drawSurface, 98, 48 * i + 33, NULL, 0);
        if (g_passengers[i].tag2Unk == -1)
            strcpy(goodName, "None");
        else
            CopyGoodName(goodName, g_passengers[i].tag2Unk);
        sprintf(text, "%s %d %s %s", "Cargo:", g_passengers[i].refUnk, "ton/s of", goodName);
        DrawText(text, g_messageArea, g_drawSurface, 98, 48 * i + 43, NULL, 0);
        sprintf(text, "%s %d", "Pay:", g_passengers[i].goldReward);
        DrawText(text, g_messageArea, g_drawSurface, 98, 48 * i + 53, NULL, 0);
    }
    DrawSmallPanel(136, 169, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 142, 175, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00058703 */
int ChooseStrandedPassengers(void)
{
    int tons;
    char marked[4];
    char i;
    char j;

    for (i = 0; i < 4; i++)
        marked[i] = 0;
    DrawStrandChoices(marked);
    PlayDigiClip("pv17.raw", g_player.nation);
    for (;;) {
        do {
            HW_IDLE();
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);
        if (g_mouseXInt > 0x88 && g_mouseYInt > 0xa9 && g_mouseXInt < 0xb8 && g_mouseYInt < 0xb9 &&
            g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(136, 169, 6, 2, 4);
            DrawText("DONE", g_smallFont, g_drawSurface, 142, 175, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(136, 169, 6, 2, 3);
            DrawText("DONE", g_smallFont, g_drawSurface, 142, 175, NULL, 0);
            ShowSurface(g_drawSurface);
            break;
        }
        if (g_mouseXInt > 0x4a && g_mouseYInt > 0x1e && g_mouseXInt < 0x5a && g_mouseYInt < 0x2e &&
            g_player.passengerCount > 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            marked[0] = 1 - marked[0];
            DrawStrandChoices(marked);
        } else if (g_mouseXInt > 0x4a && g_mouseYInt > 0x4e && g_mouseXInt < 0x5a && g_mouseYInt < 0x5e &&
                   g_player.passengerCount > 1 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            marked[1] = 1 - marked[1];
            DrawStrandChoices(marked);
        } else if (g_mouseXInt > 0x4a && g_mouseYInt > 0x7e && g_mouseXInt < 0x5a && g_mouseYInt < 0x8e &&
                   g_player.passengerCount > 2 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            marked[2] = 1 - marked[2];
            DrawStrandChoices(marked);
        } else {
            g_buttonHeld = 1;
        }
    }
    for (i = 0; i < g_player.passengerCount; i++) {
        if (marked[i] == 1) {
            if (g_passengers[i].kind == 1)
                g_player.honor = g_player.honor + -2.0f;
            if (g_passengers[i].kind == 0)
                g_player.honor = g_player.honor + -6.0f;
            if (g_passengers[i].kind == 4)
                g_player.scoreUnk = g_player.scoreUnk + -12.0f;
            if (g_passengers[i].kind == 3)
                g_player.scoreUnk = g_player.scoreUnk + -6.0f;
            for (j = i; j < g_player.passengerCount; j++) {
                g_passengers[j].destinationPort = g_passengers[j + 1].destinationPort;
                g_passengers[j].goldReward = g_passengers[j + 1].goldReward;
                g_passengers[j].tag2Unk = g_passengers[j + 1].tag2Unk;
                g_passengers[j].refUnk = g_passengers[j + 1].refUnk;
                g_passengers[j].turnsAboard = g_passengers[j + 1].turnsAboard;
                g_passengers[j].tagUnk = g_passengers[j + 1].tagUnk;
                g_passengers[j].kind = g_passengers[j + 1].kind;
                g_passengers[j].tag3Unk = g_passengers[j + 1].tag3Unk;
            }
            g_player.passengerCount--;
            marked[i] = marked[i + 1];
        }
    }
    tons = CalcTotalTons();
    g_player.cargoLoad = tons;
    return tons;
}

/* FUNCTION: HST 0x00058AE6 */
void AwardPlunderGold(char shipIndex)
{
    int amount;
    char message[80];

    if (g_ships[shipIndex].isPirate != 0)
        amount = RandomBelow(950) + 50;
    else
        amount = RandomBelow(245) + 5;
    DrawPanel(0, 0, 20, 4, 1);
    DrawText("After scouring the ship, your first mate", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    sprintf(message, "%s %d %s", "announces, we've found", amount, "gold!");
    DrawText(message, g_messageArea, g_drawSurface, 10, 20, NULL, 0);
    g_player.gold += amount;
    WaitForDoneButton(136, 30);
}
