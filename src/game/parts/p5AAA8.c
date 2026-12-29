/* Part p5AAA8 of the area game (unit u53F70): the Crew Log screen (trading log page 3). DrawCrewLogPage redraws the
 * page: the crew counts, the wage rates, the wage sums, the helmsman line and the DONE button. RunCrewLogScreen runs
 * the screen: the < and > buttons of the apprentice, sailor and soldier rows change their rate between 0 and 15, and
 * DONE returns. The original is the code at 0x5AAA8 to 0x5B4F3. Its DONE block at the end of RunCrewLogScreen jumps
 * to the ending of RunEventsLogScreen (0x5AA77), which is outside this file; see the notes.
 */
#include <conio.h>
#include <i86.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0005AAA8 */
void DrawCrewLogPage(void)
{
    char text[52];

    CopySurface(g_sceneImage, g_drawSurface);
    sprintf(text, "%s %s", "Crew of the", g_player.shipName);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0xe, NULL, 0);
    DrawText("Page 1", g_textFont, g_drawSurface, 0xee, 0xe, NULL, 0);
    DrawSurfaceLine(g_drawSurface, 0x24, 0x18, 0x11d, 0x18, 0x20, NULL);

    sprintf(text, "%s %d", "Apprentices:", g_player.apprenticeCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x22, NULL, 0);
    sprintf(text, "%s %d", "Wage Rate:", g_player.apprenticeWageRate);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x2c, NULL, 0);
    sprintf(text, "%s %d", "Apprentice Wages:", g_player.apprenticeWageRate * g_player.apprenticeCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x36, NULL, 0);

    sprintf(text, "%s %d", "Sailors:", g_player.sailorCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x4a, NULL, 0);
    sprintf(text, "%s %d", "Wage Rate:", g_player.sailorWageRate);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x54, NULL, 0);
    sprintf(text, "%s %d", "Sailor Wages:", g_player.sailorWageRate * g_player.sailorCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x5e, NULL, 0);

    sprintf(text, "%s %d", "Soldiers:", g_player.soldierCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x72, NULL, 0);
    sprintf(text, "%s %d", "Wage Rate:", g_player.soldierWageRate);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x7c, NULL, 0);
    sprintf(text, "%s %d", "Soldier Wages:", g_player.soldierWageRate * g_player.soldierCount);
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x86, NULL, 0);

    DrawSmallPanel(0xa0, 0x26, 2, 2, 1);
    DrawTextInColor(0x20, "<", g_smallFont, g_drawSurface, 0xa7, 0x2c, NULL, 0);
    DrawSmallPanel(0xb0, 0x26, 2, 2, 1);
    DrawTextInColor(0x20, ">", g_smallFont, g_drawSurface, 0xb6, 0x2c, NULL, 0);
    DrawSmallPanel(0xa0, 0x4e, 2, 2, 1);
    DrawTextInColor(0x20, "<", g_smallFont, g_drawSurface, 0xa7, 0x54, NULL, 0);
    DrawSmallPanel(0xb0, 0x4e, 2, 2, 1);
    DrawTextInColor(0x20, ">", g_smallFont, g_drawSurface, 0xb6, 0x54, NULL, 0);
    DrawSmallPanel(0xa0, 0x75, 2, 2, 1);
    DrawTextInColor(0x20, "<", g_smallFont, g_drawSurface, 0xa7, 0x7b, NULL, 0);
    DrawSmallPanel(0xb0, 0x75, 2, 2, 1);
    DrawTextInColor(0x20, ">", g_smallFont, g_drawSurface, 0xb6, 0x7b, NULL, 0);

    /* Each arm appends its own word. A skill above 100 appends none, so the line stays "Helmsman: ". */
    strcpy(text, "Helmsman:");
    if (g_player.hasHelmsman != 0) {
        strcat(text, " ");
        if (g_player.helmsmanSkill < 0x15) {
            strcat(text, "poor");
        } else if (g_player.helmsmanSkill < 0x33) {
            strcat(text, "average");
        } else if (g_player.helmsmanSkill < 0x4c) {
            strcat(text, "good");
        } else if (g_player.helmsmanSkill < 0x5b) {
            strcat(text, "very good");
        } else if (g_player.helmsmanSkill < 0x65) {
            strcat(text, "excellent");
        }
    } else {
        strcat(text, "None");
    }
    DrawText(text, g_textFont, g_drawSurface, 0x25, 0x9a, NULL, 0);
    if (g_player.hasHelmsman != 0) {
        sprintf(text, "%s %d", "Helmsman Wage:", g_player.helmsmanWage);
        DrawText(text, g_textFont, g_drawSurface, 0x25, 0xa4, NULL, 0);
    }

    DrawSmallPanel(0x88, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0005B037 */
void RunCrewLogScreen(void)
{
    DrawCrewLogPage();
    FadeInPalette(g_palette, 0);
    while (1) {
        do {
            DrawMouseCursor(g_drawSurface);
            UpdateSoundStream();
            if (kbhit())
                HandleKeyPress();
            g_mouseXInt = g_mouseX;
            g_mouseYInt = g_mouseY;
            if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
                g_buttonHeld = 0;
        } while (g_mouseLeftHeld == 0 || g_buttonHeld != 0);
        g_buttonHeld = 1;

        /* DONE: x 137 to 183, y 185 to 198. */
        if (g_mouseXInt > 0x88 && g_mouseYInt > 0xb8 && g_mouseXInt < 0xb8 && g_mouseYInt < 0xc7)
            break;

        /* The six < and > buttons: apprentice (y 39 to 53), sailor (y 79 to 93) and soldier (y 118 to 132) rows.
         * A press shows the pressed button, waits 50 ticks, moves the rate between 0 and 15 and redraws the page. */
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x26 && g_mouseXInt < 0xb0 && g_mouseYInt < 0x36) {
            DrawSmallPanel(0xa0, 0x26, 2, 2, 2);
            DrawText("<", g_smallFont, g_drawSurface, 0xa7, 0x2c, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.apprenticeWageRate > 0)
                g_player.apprenticeWageRate = g_player.apprenticeWageRate - 1;
            DrawCrewLogPage();
        }
        if (g_mouseXInt > 0xb0 && g_mouseYInt > 0x26 && g_mouseXInt < 0xc0 && g_mouseYInt < 0x36) {
            DrawSmallPanel(0xb0, 0x26, 2, 2, 2);
            DrawText(">", g_smallFont, g_drawSurface, 0xb6, 0x2c, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.apprenticeWageRate < 0xf)
                g_player.apprenticeWageRate = g_player.apprenticeWageRate + 1;
            DrawCrewLogPage();
        }
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x4e && g_mouseXInt < 0xb0 && g_mouseYInt < 0x5e) {
            DrawSmallPanel(0xa0, 0x4e, 2, 2, 2);
            DrawText("<", g_smallFont, g_drawSurface, 0xa7, 0x54, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.sailorWageRate > 0)
                g_player.sailorWageRate = g_player.sailorWageRate - 1;
            DrawCrewLogPage();
        }
        if (g_mouseXInt > 0xb0 && g_mouseYInt > 0x4e && g_mouseXInt < 0xc0 && g_mouseYInt < 0x5e) {
            DrawSmallPanel(0xb0, 0x4e, 2, 2, 2);
            DrawText(">", g_smallFont, g_drawSurface, 0xb6, 0x54, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.sailorWageRate < 0xf)
                g_player.sailorWageRate = g_player.sailorWageRate + 1;
            DrawCrewLogPage();
        }
        if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x75 && g_mouseXInt < 0xb0 && g_mouseYInt < 0x85) {
            DrawSmallPanel(0xa0, 0x75, 2, 2, 2);
            DrawText("<", g_smallFont, g_drawSurface, 0xa7, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.soldierWageRate > 0)
                g_player.soldierWageRate = g_player.soldierWageRate - 1;
            DrawCrewLogPage();
        }
        if (g_mouseXInt > 0xb0 && g_mouseYInt > 0x75 && g_mouseXInt < 0xc0 && g_mouseYInt < 0x85) {
            DrawSmallPanel(0xb0, 0x75, 2, 2, 2);
            DrawText(">", g_smallFont, g_drawSurface, 0xb6, 0x7b, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.soldierWageRate < 0xf)
                g_player.soldierWageRate = g_player.soldierWageRate + 1;
            DrawCrewLogPage();
        }
    }
    DrawSmallPanel(0x88, 0xb8, 6, 2, 2);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
    delay(50);
    DrawSmallPanel(0x88, 0xb8, 6, 2, 1);
    DrawTextInColor(0x20, "DONE", g_smallFont, g_drawSurface, 0x8e, 0xbe, NULL, 0);
    ShowSurface(g_drawSurface);
}
