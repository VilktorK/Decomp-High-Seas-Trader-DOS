/* Part p598AF of the area game (unit u53AA1): the Journal screen (DrawJournalPage, RunJournalScreen) and the
 * Events Log screen (DrawEventsLogPage, RunEventsLogScreen), with the port list helpers that the port list
 * screen uses (ComparePortNames, PassValueUnk, BuildRevealedPortList). The original is the code at 0x598AF to
 * 0x5AAA8.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x000598AF */
/* The old-style definition: the callers pass the page as an int. */
void DrawJournalPage(page)
    char page;
{
    char text[52];
    char shipName[20];
    char order[6] = "\0\0\0\0\0";
    int i;
    int n;
    int bank;
    char count;

    CopySurface(g_sceneImage, g_drawSurface);
    /* n counts the entries of order, and on page 0 it holds the gold on board. */
    n = 0;
    for (i = g_player.nation; i < 5; i++)
        order[n++] = i;
    for (i = 0; i < g_player.nation; i++)
        order[n++] = i;
    sprintf(text, "%s %s", "Journal of", g_player.captainName);
    DrawText(text, g_textFont, g_drawSurface, 34, 13, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 33, 23, 192, 23, 32, NULL);
    if (page == 0) {
        n = g_player.gold;
        bank = 0;
        for (i = 0; i < 5; i = i + 1)
            bank += g_bankAccounts[i].bankBalance;
        sprintf(text, "%s %d", "Total wealth:", n + bank);
        DrawText(text, g_textFont, g_drawSurface, 34, 33, NULL, 0);
        sprintf(text, "%s %d", "Wealth on board:", n);
        DrawText(text, g_textFont, g_drawSurface, 34, 43, NULL, 0);
        sprintf(text, "%s %d", "Wealth in banks:", bank);
        DrawText(text, g_textFont, g_drawSurface, 34, 53, NULL, 0);
        DrawText("National Relationships:", g_textFont, g_drawSurface, 34, 73, NULL, 0);
        CopyCapturedNationName(order[0], text);
        strcat(text, " ");
        strcat(text, "with...");
        DrawText(text, g_textFont, g_drawSurface, 34, 93, NULL, 0);
        count = 0;
        for (i = 1; i < 5; i = i + 1) {
            CopyCapturedNationName(order[i], text);
            if (DescribeNationRelation(order[0], order[i], shipName) == 1) {
                strcat(text, shipName);
                DrawText(text, g_textFont, g_drawSurface, 34, count * 10 + 103, NULL, 0);
                count++;
            }
        }
        if (g_shipOnOrder == 1) {
            switch (g_commission.shipType) {
            case 0:
                strcpy(shipName, "Fluyt");
                break;
            case 1:
                strcpy(shipName, "Corvette");
                break;
            case 2:
                strcpy(shipName, "Merchant");
                break;
            case 3:
                strcpy(shipName, "Frigate");
                break;
            case 4:
                strcpy(shipName, "East Indiaman");
                break;
            case 5:
                strcpy(shipName, "Fourth-Rate");
                break;
            }
            sprintf(text, "%s %s", "Commission:", shipName);
            DrawText(text, g_textFont, g_drawSurface, 34, 150, NULL, 0);
            sprintf(text, "%s %s", "At:", g_ports[g_commission.port].name);
            DrawText(text, g_textFont, g_drawSurface, 34, 160, NULL, 0);
            sprintf(text, "%s %d %s", "Available in:", g_commission.monthsLeft, "months");
            DrawText(text, g_textFont, g_drawSurface, 34, 170, NULL, 0);
        }
    }
    if (page == 1) {
        DrawText("National Relationships:", g_textFont, g_drawSurface, 34, 33, NULL, 0);
        CopyCapturedNationName(order[1], text);
        strcat(text, " ");
        strcat(text, "with...");
        DrawText(text, g_textFont, g_drawSurface, 34, 53, NULL, 0);
        count = 0;
        for (i = 0; i < 5; i = i + 1) {
            if (order[i] != order[1]) {
                CopyCapturedNationName(order[i], text);
                if (DescribeNationRelation(order[1], order[i], shipName) == 1) {
                    strcat(text, shipName);
                    DrawText(text, g_textFont, g_drawSurface, 34, count * 10 + 63, NULL, 0);
                    count++;
                }
            }
        }
        CopyCapturedNationName(order[2], text);
        strcat(text, " ");
        strcat(text, "with...");
        DrawText(text, g_textFont, g_drawSurface, 34, 113, NULL, 0);
        count = 0;
        for (i = 0; i < 5; i = i + 1) {
            if (order[i] != order[2]) {
                CopyCapturedNationName(order[i], text);
                if (DescribeNationRelation(order[2], order[i], shipName) == 1) {
                    strcat(text, shipName);
                    DrawText(text, g_textFont, g_drawSurface, 34, count * 10 + 123, NULL, 0);
                    count++;
                }
            }
        }
    }
    if (page == 2) {
        DrawText("National Relationships:", g_textFont, g_drawSurface, 34, 33, NULL, 0);
        CopyCapturedNationName(order[3], text);
        strcat(text, " ");
        strcat(text, "with...");
        DrawText(text, g_textFont, g_drawSurface, 34, 53, NULL, 0);
        count = 0;
        for (i = 0; i < 5; i = i + 1) {
            if (order[i] != order[3]) {
                CopyCapturedNationName(order[i], text);
                if (DescribeNationRelation(order[3], order[i], shipName) == 1) {
                    strcat(text, shipName);
                    DrawText(text, g_textFont, g_drawSurface, 34, count * 10 + 63, NULL, 0);
                    count++;
                }
            }
        }
        CopyCapturedNationName(order[4], text);
        strcat(text, " ");
        strcat(text, "with...");
        DrawText(text, g_textFont, g_drawSurface, 34, 113, NULL, 0);
        count = 0;
        for (i = 0; i < 5; i = i + 1) {
            if (order[i] != order[4]) {
                CopyCapturedNationName(order[i], text);
                if (DescribeNationRelation(order[4], order[i], shipName) == 1) {
                    strcat(text, shipName);
                    DrawText(text, g_textFont, g_drawSurface, 34, count * 10 + 123, NULL, 0);
                    count++;
                }
            }
        }
    }
    DrawSmallPanel(0x5c, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, NULL, 0);
    if (page > 0) {
        DrawSmallPanel(0x2c, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, NULL, 0);
    }
    if (page < 2) {
        DrawSmallPanel(0x8c, 0xb8, 6, 2, 1);
        DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0005A176 */
void RunJournalScreen(void)
{
    char page;

    page = 0;
    DrawJournalPage(0);
    FadeInPalette(g_palette, 0);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;
        if (g_mouseXInt > 92 && g_mouseYInt > 184 && g_mouseXInt < 140 && g_mouseYInt < 199)
            break;
        if (g_mouseXInt > 44 && g_mouseYInt > 184 && g_mouseXInt < 91 && g_mouseYInt < 199 && page > 0) {
            DrawSmallPanel(0x2c, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x2c, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x32, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            PlaySoundEffect(0x15);
            page--;
            DrawJournalPage(page);
        }
        if (g_mouseXInt > 140 && g_mouseYInt > 184 && g_mouseXInt < 187 && g_mouseYInt < 199 && page < 2) {
            DrawSmallPanel(0x8c, 0xb8, 6, 2, 2);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x8c, 0xb8, 6, 2, 1);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0x92, 0xbe, NULL, 0);
            ShowSurface(g_drawSurface);
            PlaySoundEffect(0x15);
            page++;
            DrawJournalPage(page);
        }
    }
    DrawSmallPanel(0x5c, 0xb8, 6, 2, 2);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x5c, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x62, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* The qsort comparator: the names at offset 0 of two entries, compared with stricmp (a tail jump). */
/* FUNCTION: HST 0x0005A4E5 */
int ComparePortNames(void *first, void *second)
{
    return stricmp(first, second);
}

/* FUNCTION: HST 0x0005A4F4 */
int PassValueUnk(int value)
{
    return value;
}

/* A port list entry is 24 bytes: the name at offset 0 and the port index as an int at offset 20 (p2A09C reads it). */
/* FUNCTION: HST 0x0005A4FF */
void BuildRevealedPortList(char *entries)
{
    int i;
    int n;

    n = 0;
    g_revealedPortCount = 0;
    for (i = 0; i < 62; i++) {
        if (g_portInfos[i].revealed != 0) {
            strcpy(entries + n * 24, g_ports[i].name);
            *((int *)(entries + n * 24 + 20)) = i;
            n++;
            g_revealedPortCount++;
        }
    }
    if (g_revealedPortCount != 0)
        qsort(entries, g_revealedPortCount, 24, ComparePortNames);
}

/* FUNCTION: HST 0x0005A595 */
void DrawEventsLogPage(int firstLine, int gossipCount)
{
    char text[80];
    int i;
    int y;

    y = 28;
    CopySurface(g_sceneImage, g_drawSurface);
    DrawText("Events Log", g_textFont, g_drawSurface, 37, 14, NULL, 0);
    sprintf(text, "%s %d", "Page", firstLine / 10 + 1);
    DrawText(text, g_textFont, g_drawSurface, 230, 14, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 36, 24, 285, 24, 32, NULL);

    for (i = firstLine; i < firstLine + 10; i += 2) {
        if (i == g_gossipCount)
            break;
        DrawText(g_gossipMessages[i], g_textFont, g_drawSurface, 18, y, NULL, 0);
        y += 10;
        DrawText(g_gossipMessages[i + 1], g_textFont, g_drawSurface, 18, y, NULL, 0);
        y += 20;
    }
    if (firstLine > 0) {
        DrawSmallPanel(0x58, 0xa9, 6, 2, 1);
        DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x5e, 0xaf, NULL, 0);
    }
    DrawSmallPanel(0x88, 0xa9, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
    if (firstLine + 10 < gossipCount) {
        DrawSmallPanel(0xb8, 0xa9, 6, 2, 1);
        DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xbe, 0xaf, NULL, 0);
    }
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0005A7AF */
void RunEventsLogScreen(void)
{
    int page;

    page = 0;
    DrawEventsLogPage(0, g_gossipCount);
    FadeInPalette(g_palette, 0);
    for (;;) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit() != 0)
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0);

        if (g_mouseXInt > 136 && g_mouseYInt > 169 && g_mouseXInt < 184 && g_mouseYInt < 185 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x88, 0xa9, 6, 2, 2);
            DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawSmallPanel(0x88, 0xa9, 6, 2, 1);
            DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            return;
        }
        if (g_mouseXInt > 88 && g_mouseYInt > 169 && g_mouseXInt < 136 && g_mouseYInt < 185 && page > 0 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x58, 0xa9, 6, 2, 2);
            DrawTextInColor(0x20, "PREV", g_smallFont, g_drawSurface, 0x5e, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            page -= 10;
            PlaySoundEffect(0x15);
            DrawEventsLogPage(page, g_gossipCount);
            continue;
        }
        if (g_mouseXInt > 184 && g_mouseYInt > 169 && g_mouseXInt < 232 && g_mouseYInt < 185 && page + 1 <= g_gossipCount && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0xb8, 0xa9, 6, 2, 2);
            DrawTextInColor(0x20, "NEXT", g_smallFont, g_drawSurface, 0xbe, 0xaf, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            page += 10;
            PlaySoundEffect(0x15);
            DrawEventsLogPage(page, g_gossipCount);
            continue;
        }
        g_buttonHeld = 1;
    }
}
