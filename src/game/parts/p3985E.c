/* Part p3985E of the area game: the crew hire offer of a tavern (DrawCrewHireOffer, RunCrewHireScreen), the
 * Dockmaster's news page (DrawNewsPage, RunDockmasterNews) and the name of a region (CopyRegionName). The original
 * is the code at 0x3985E to 0x3AB59.
 */
#include <conio.h>
#include <dos.h>
#include <stdio.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0003985E */
void DrawCrewHireOffer(int crewKind, int hireCount)
{
    char pronoun[20];
    char line[76];

    DrawPanel(0x32, 0x32, 0xd, 9, 1);
    if (crewKind == 1)
        sprintf(line, "%d %s ", g_tavernOption0Unk, "eager");
    if (crewKind == 2)
        sprintf(line, "%d %s ", g_tavernOption1Unk, "eager");
    if (crewKind == 3)
        sprintf(line, "%d %s ", g_tavernOption2Unk, "eager");

    switch (crewKind) {
    case 1:
        if (g_tavernOption0Unk > 1) {
            strcat(line, "sailors approach");
            strcpy(pronoun, "their");
        } else {
            strcat(line, "sailor approaches");
            strcpy(pronoun, "his");
        }
        break;
    case 2:
        if (g_tavernOption1Unk > 1) {
            strcat(line, "soldiers approach");
            strcpy(pronoun, "their");
        } else {
            strcat(line, "soldier approaches");
            strcpy(pronoun, "his");
        }
        break;
    case 3:
        if (g_tavernOption2Unk > 1) {
            strcat(line, "apprentices approach");
            strcpy(pronoun, "their");
        } else {
            strcat(line, "apprentice approaches");
            strcpy(pronoun, "his");
        }
        break;
    }
    DrawText(line, g_messageArea, g_drawSurface, 0x3c, 0x3c, NULL, 0);

    sprintf(line, "%s ", "you,  eager to test");
    strcat(line, pronoun);
    DrawText(line, g_messageArea, g_drawSurface, 0x3c, 0x46, NULL, 0);
    DrawText("mettle on the high seas.", g_messageArea, g_drawSurface, 0x3c, 0x50, NULL, 0);

    sprintf(line, "%s ", "Morale:");
    switch (crewKind) {
    case 1:
        if (g_tavernSailorMorale < 11)
            strcat(line, "Mutinous");
        else if (g_tavernSailorMorale < 27)
            strcat(line, "Very Low");
        else if (g_tavernSailorMorale < 43)
            strcat(line, "Low");
        else if (g_tavernSailorMorale < 59)
            strcat(line, "Mediocre");
        else if (g_tavernSailorMorale < 75)
            strcat(line, "High");
        else if (g_tavernSailorMorale < 91)
            strcat(line, "Very High");
        else
            strcat(line, "Excellent");
        break;
    case 2:
        if (g_tavernSoldierMorale < 11)
            strcat(line, "Mutinous");
        else if (g_tavernSoldierMorale < 27)
            strcat(line, "Very Low");
        else if (g_tavernSoldierMorale < 43)
            strcat(line, "Low");
        else if (g_tavernSoldierMorale < 59)
            strcat(line, "Mediocre");
        else if (g_tavernSoldierMorale < 75)
            strcat(line, "High");
        else if (g_tavernSoldierMorale < 91)
            strcat(line, "Very High");
        else
            strcat(line, "Excellent");
        break;
    case 3:
        if (g_tavernApprenticeMorale < 11)
            strcat(line, "Mutinous");
        else if (g_tavernApprenticeMorale < 27)
            strcat(line, "Very Low");
        else if (g_tavernApprenticeMorale < 43)
            strcat(line, "Low");
        else if (g_tavernApprenticeMorale < 59)
            strcat(line, "Mediocre");
        else if (g_tavernApprenticeMorale < 75)
            strcat(line, "High");
        else if (g_tavernApprenticeMorale < 91)
            strcat(line, "Very High");
        else
            strcat(line, "Excellent");
        break;
    }
    DrawText(line, g_messageArea, g_drawSurface, 0x3c, 0x5a, NULL, 0);

    sprintf(line, "%s %d ", "Hire", hireCount);
    switch (crewKind) {
    case 1:
        if (hireCount != 1)
            strcat(line, "sailors");
        else
            strcat(line, "sailor");
        break;
    case 2:
        if (hireCount != 1)
            strcat(line, "soldiers");
        else
            strcat(line, "soldier");
        break;
    case 3:
        if (hireCount != 1)
            strcat(line, "apprentices");
        else
            strcat(line, "apprentice");
        break;
    }
    DrawText(line, g_messageArea, g_drawSurface, 0x72, 0x64, NULL, 0);

    DrawSmallPanel(0x80, 0x70, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x85, 0x76, NULL, 0);
    DrawSmallPanel(0x90, 0x70, 2, 2, 3);
    DrawText(">", g_smallFont, g_drawSurface, 0x95, 0x76, NULL, 0);
    DrawSmallPanel(0x64, 0xaa, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x76, 0xb0, NULL, 0);
    DrawSmallPanel(0x97, 0xaa, 6, 2, 3);
    DrawText("CANCEL", g_smallFont, g_drawSurface, 0xa3, 0xb0, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00039CEF */
void RunCrewHireScreen(int crewKind)
{
    int hireCount;
    int total;
    int newTotal;
    int moraleSum;
    int newHands;

    hireCount = 0;
    CopySurface(g_drawSurface, g_sceneImage);
    DrawCrewHireOffer(crewKind, 0);
    switch (crewKind) {
    case 1:
        if (g_tavernOption0Unk > 1)
            PlayDigiClip("b02.raw", -1);
        if (g_tavernOption0Unk == 1)
            PlayDigiClip("b01.raw", -1);
        break;
    case 2:
        if (g_tavernOption1Unk > 1)
            PlayDigiClip("a02.raw", -1);
        if (g_tavernOption1Unk == 1)
            PlayDigiClip("a01.raw", -1);
        break;
    case 3:
        if (g_tavernOption2Unk > 1)
            PlayDigiClip("c02.raw", -1);
        if (g_tavernOption2Unk == 1)
            PlayDigiClip("c01.raw", -1);
        break;
    }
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
        if (g_mouseXInt > 100 && g_mouseYInt > 170 && g_mouseXInt < 148 && g_mouseYInt < 186 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            total = g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount;
            newTotal = total + hireCount;
            moraleSum = g_player.morale * total;
            newHands = newTotal - total;
            if (crewKind == 1) {
                g_tavernOption0Unk -= hireCount;
                g_player.sailorCount += hireCount;
                if (hireCount > 0)
                    g_player.morale = (moraleSum + newHands * g_tavernSailorMorale) / newTotal;
            } else if (crewKind == 2) {
                g_tavernOption1Unk -= hireCount;
                g_player.soldierCount += hireCount;
                if (hireCount > 0)
                    g_player.morale = (moraleSum + newHands * g_tavernSoldierMorale) / newTotal;
            } else if (crewKind == 3) {
                g_tavernOption2Unk -= hireCount;
                g_player.apprenticeCount += hireCount;
                if (hireCount > 0)
                    g_player.morale = (moraleSum + newHands * g_tavernApprenticeMorale) / newTotal;
            }
            DrawSmallPanel(0x64, 0xaa, 6, 2, 4);
            DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0x76, 0xb0, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            CloseSoundStream();
            return;
        }
        if (g_mouseXInt > 151 && g_mouseYInt > 170 && g_mouseXInt < 202 & g_mouseYInt < 186 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(0x97, 0xaa, 6, 2, 4);
            DrawTextInColor(0x2c, "CANCEL", g_smallFont, g_drawSurface, 0xa3, 0xb0, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            DrawCrewHireOffer(crewKind, 0);
            CloseSoundStream();
            return;
        }
        if (g_mouseXInt > 128 && g_mouseYInt > 112 && g_mouseXInt < 144 && g_mouseYInt < 128 && hireCount > 0) {
            hireCount--;
            DrawCrewHireOffer(crewKind, hireCount);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_HIRE_STEP]);
        } else if (g_mouseXInt > 144 && g_mouseYInt > 112 && g_mouseXInt < 160 && g_mouseYInt < 128) {
            if (crewKind == 1 && hireCount + 1 <= g_tavernOption0Unk &&
                g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount + hireCount <
                    g_shipClasses[g_player.shipType].crewCapacity)
                hireCount++;
            else if (crewKind == 2 && hireCount + 1 <= g_tavernOption1Unk &&
                g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount + hireCount <
                    g_shipClasses[g_player.shipType].crewCapacity)
                hireCount++;
            else if (crewKind == 3 && hireCount + 1 <= g_tavernOption2Unk &&
                g_player.sailorCount + g_player.soldierCount + g_player.apprenticeCount + hireCount <
                    g_shipClasses[g_player.shipType].crewCapacity)
                hireCount++;
            DrawCrewHireOffer(crewKind, hireCount);
            delay(g_scrollDelay);
            delay(g_delayTable[DELAY_HIRE_STEP]);
        } else {
            g_buttonHeld = 1;
        }
    }
}

/* FUNCTION: HST 0x0003A1DB */
void DrawNewsPage(char *firstLine, char *secondLine)
{
    char month[20];
    char line[52];

    DrawPanel(0, 0, 0x14, 6, 1);
    /* The month 255 (see DrawSeaDate) leaves month unset. The slot holds a memory address, so the original draws glyphs from
     * outside the font, which differ from machine to machine. The portable build draws no month. */
    HW_LEFT(month[0], 0);
    switch (g_lastNewsMonth) {
    case 0:
        strcpy(month, "January,");
        break;
    case 1:
        strcpy(month, "February,");
        break;
    case 2:
        strcpy(month, "March,");
        break;
    case 3:
        strcpy(month, "April,");
        break;
    case 4:
        strcpy(month, "May,");
        break;
    case 5:
        strcpy(month, "June,");
        break;
    case 6:
        strcpy(month, "July,");
        break;
    case 7:
        strcpy(month, "August,");
        break;
    case 8:
        strcpy(month, "September,");
        break;
    case 9:
        strcpy(month, "October,");
        break;
    case 10:
        strcpy(month, "November,");
        break;
    case 11:
        strcpy(month, "December,");
        break;
    }
    sprintf(line, "%s %s %d", "The Dockmaster has news!", month, g_lastNewsYear);
    DrawText(line, g_messageArea, g_drawSurface, 0x26, 0xa, NULL, 0);
    DrawText(firstLine, g_messageArea, g_drawSurface, 8, 0x28, NULL, 0);
    DrawText(secondLine, g_messageArea, g_drawSurface, 8, 0x32, NULL, 0);
    DrawSmallPanel(0x56, 0x49, 6, 2, 3);
    DrawText("PREV", g_smallFont, g_drawSurface, 0x5c, 0x4f, NULL, 0);
    DrawSmallPanel(0x86, 0x49, 6, 2, 3);
    DrawText("NEXT", g_smallFont, g_drawSurface, 0x8c, 0x4f, NULL, 0);
    DrawSmallPanel(0xb6, 0x49, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xbc, 0x4f, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0003A42B */
void RunDockmasterNews(void)
{
    int count;
    int page;
    char secondName[20];
    char firstName[20];
    char news[15][2][80];
    char nationCol;
    char nationRow;

    count = 0;
    page = 0;
    for (nationCol = 1; nationCol < 5; nationCol++) {
        for (nationRow = 0; nationRow < 4; nationRow++) {
            if (g_lastNationRelation[nationRow][nationCol] == g_nationRelation[nationRow][nationCol])
                continue;
            if (g_nationRelation[nationRow][nationCol] == 0)
                continue;
            switch (nationCol) {
            case 1:
                strcpy(firstName, "England");
                break;
            case 2:
                strcpy(firstName, "Spain");
                break;
            case 3:
                strcpy(firstName, "France");
                break;
            case 4:
                strcpy(firstName, "Portugal");
                break;
            }
            switch (nationRow) {
            case 0:
                strcpy(secondName, "Holland");
                break;
            case 1:
                strcpy(secondName, "England");
                break;
            case 2:
                strcpy(secondName, "Spain");
                break;
            case 3:
                strcpy(secondName, "France");
                break;
            }
            if (g_lastNationRelation[nationRow][nationCol] == 1 && g_nationRelation[nationRow][nationCol] == 3) {
                sprintf(news[count][0], "%s %s %s %s", firstName, "and", secondName, "have set aside their");
                sprintf(news[count][1], "%s", "differences, and are now allies!");
            } else if (g_lastNationRelation[nationRow][nationCol] == 1
                       && g_nationRelation[nationRow][nationCol] == 2) {
                sprintf(news[count][0], "%s %s", "The long conflict between", firstName);
                sprintf(news[count][1], "%s %s %s", "and", secondName, "has ended.");
            } else if (g_lastNationRelation[nationRow][nationCol] == 2
                       && g_nationRelation[nationRow][nationCol] == 3) {
                sprintf(news[count][0], "%s %s %s", firstName, "has banded together with", secondName);
                sprintf(news[count][1], "%s", "as a political ally.");
            } else if (g_lastNationRelation[nationRow][nationCol] == 2
                       && g_nationRelation[nationRow][nationCol] == 1) {
                sprintf(news[count][0], "%s %s %s", "Minor hostilities between", firstName, "and");
                sprintf(news[count][1], "%s %s", secondName, "have erupted into war!");
            } else if (g_lastNationRelation[nationRow][nationCol] == 3
                       && g_nationRelation[nationRow][nationCol] == 2) {
                sprintf(news[count][0], "%s %s", "The long standing alliance between", firstName);
                sprintf(news[count][1], "%s %s %s", "and", secondName, "has been dissolved.");
            } else if (g_lastNationRelation[nationRow][nationCol] == 3
                       && g_nationRelation[nationRow][nationCol] == 1) {
                sprintf(news[count][0], "%s %s", "I was shocked to hear that", firstName);
                sprintf(news[count][1], "%s %s.", "declared war on its former ally", secondName);
            }
            count++;
        }
    }

    if (count == 0)
        return;
    count--;
    for (nationCol = 1; nationCol < 5; nationCol++) {
        for (nationRow = 0; nationRow < 4; nationRow++) {
            g_lastNationRelation[nationRow][nationCol] = g_nationRelation[nationRow][nationCol];
            g_relationTableUnk[nationRow][nationCol] = g_nationRelation[nationRow][nationCol];
        }
    }
    DrawNewsPage(news[page][0], news[page][1]);

    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit() != 0)
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0)
            continue;

        if (g_mouseXInt > 182 && g_mouseYInt > 73 && g_mouseXInt < 230 && g_mouseYInt < 89)
            break;

        if (g_mouseXInt > 86 && g_mouseYInt > 73 && g_mouseXInt < 134 && g_mouseYInt < 89) {
            DrawSmallPanel(0x56, 0x49, 6, 2, 4);
            DrawTextInColor(0x2c, "PREV", g_smallFont, g_drawSurface, 0x5c, 0x4f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            if (page > 0)
                page--;
            DrawNewsPage(news[page][0], news[page][1]);
            delay(100);
        }
        if (g_mouseXInt > 134 && g_mouseYInt > 73 && g_mouseXInt < 182 && g_mouseYInt < 89) {
            DrawSmallPanel(0x86, 0x49, 6, 2, 4);
            DrawTextInColor(0x2c, "NEXT", g_smallFont, g_drawSurface, 0x8c, 0x4f, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(0x32);
            if (count > page)
                page++;
            DrawNewsPage(news[page][0], news[page][1]);
            delay(100);
        }
    }

    DrawSmallPanel(0xb6, 0x49, 6, 2, 4);
    DrawTextInColor(0x2c, "DONE", g_smallFont, g_drawSurface, 0xbc, 0x4f, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(0x32);
    DrawSmallPanel(0xb6, 0x49, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0xbc, 0x4f, NULL, 0);
    ShowSurface(g_drawSurface);
    g_lastNewsYear = g_gameYear;
    g_lastNewsMonth = g_month;
}

/* FUNCTION: HST 0x0003AAE7 */
void CopyRegionName(char *buffer, int region)
{
    switch (region) {
    case 0:
        strcpy(buffer, "North America");
        break;
    case 1:
        strcpy(buffer, "the West Indies");
        break;
    case 2:
        strcpy(buffer, "the Mediterranean");
        break;
    case 3:
        strcpy(buffer, "the Far East");
        break;
    case 4:
        strcpy(buffer, "Africa");
        break;
    case 5:
        strcpy(buffer, "the Middle East");
        break;
    case 6:
        strcpy(buffer, "India");
        break;
    case 7:
        strcpy(buffer, "Northern Europe");
        break;
    }
}
