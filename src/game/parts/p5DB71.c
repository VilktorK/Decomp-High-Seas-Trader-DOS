/* Part p5DB71 of the area game (unit u5DB71): the cabin's rations screen (the four ration levels, their
 * stores, the health and morale words and the plus and minus buttons) and the four warnings that the
 * rations raise (the current rations, the crew's complaints, next month's rations and talk of mutiny).
 * The original is the code at 0x5DB71 to 0x5EF03.
 */
#include <conio.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0005DB71 */
void CopyRationLevelName(char *text, char level)
{
    switch (level) {
    case 0:
        strcpy(text, "None");
        break;
    case 1:
        strcpy(text, "Meager");
        break;
    case 2:
        strcpy(text, "Adequate");
        break;
    case 3:
        strcpy(text, "Extra");
        break;
    }
}

/* FUNCTION: HST 0x0005DBBC */
void DrawRationsScreen(void)
{
    char months[20];
    char text[52];

    DrawPanel(0, 0, 20, 11, 1);
    DrawText("Current Rations for All Crew", g_messageArea, g_drawSurface, 0x50, 0xb, 0, 0);
    DrawText("Water:", g_messageArea, g_drawSurface, 0xe, 0x21, 0, 0);
    /* A crew of one or two can take the water below zero; the level is then -1 and text is not set. The slot is empty from
     * the second draw on. At the first draw it holds a heap address, which differs from machine to machine. */
    HW_LEFT(text[0], 0);
    CopyRationLevelName(text, g_player.waterRation);
    DrawText(text, g_messageArea, g_drawSurface, 0x5b, 0x21, 0, 0);
    if (g_player.water == 0)
        strcpy(text, "No water!");
    else
        sprintf(text, "%d %s", g_player.water, "servings stored");
    DrawText(text, g_messageArea, g_drawSurface, 0xe, 0x2f, 0, 0);
    DrawSmallPanel(0x3a, 0x1e, 2, 2, 3);
    DrawSmallPanel(0x4a, 0x1e, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x40, 0x24, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x50, 0x24, 0, 0);
    DrawText("Meat:", g_messageArea, g_drawSurface, 0x9b, 0x21, 0, 0);
    CopyRationLevelName(text, g_player.meatRation);
    DrawText(text, g_messageArea, g_drawSurface, 0xe2, 0x21, 0, 0);
    if (g_player.meat == 0)
        strcpy(text, "No meat!");
    else
        sprintf(text, "%d %s", g_player.meat, "servings stored");
    DrawText(text, g_messageArea, g_drawSurface, 0x9b, 0x2f, 0, 0);
    DrawSmallPanel(0xc1, 0x1e, 2, 2, 3);
    DrawSmallPanel(0xd1, 0x1e, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0xc7, 0x24, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0xd7, 0x24, 0, 0);
    DrawText("Rum:", g_messageArea, g_drawSurface, 0xe, 0x5b, 0, 0);
    CopyRationLevelName(text, g_player.rumRation);
    DrawText(text, g_messageArea, g_drawSurface, 0x5b, 0x5b, 0, 0);
    if (g_player.rum == 0)
        strcpy(text, "No rum!");
    else
        sprintf(text, "%d %s", g_player.rum, "servings stored");
    DrawText(text, g_messageArea, g_drawSurface, 0xe, 0x69, 0, 0);
    DrawSmallPanel(0x3a, 0x57, 2, 2, 3);
    DrawSmallPanel(0x4a, 0x57, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0x40, 0x5d, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0x50, 0x5d, 0, 0);
    DrawText("Fruit:", g_messageArea, g_drawSurface, 0x99, 0x5b, 0, 0);
    CopyRationLevelName(text, g_player.fruitRation);
    DrawText(text, g_messageArea, g_drawSurface, 0xe2, 0x5b, 0, 0);
    if (g_player.fruitStock == 0)
        strcpy(text, "No fruit!");
    else
        sprintf(text, "%d %s", g_player.fruitStock, "servings stored");
    DrawText(text, g_messageArea, g_drawSurface, 0x99, 0x69, 0, 0);
    DrawSmallPanel(0xc1, 0x57, 2, 2, 3);
    DrawSmallPanel(0xd1, 0x57, 2, 2, 3);
    DrawText("<", g_smallFont, g_drawSurface, 0xc7, 0x5d, 0, 0);
    DrawText(">", g_smallFont, g_drawSurface, 0xd7, 0x5d, 0, 0);
    strcpy(text, "Health:");
    strcat(text, " ");
    if (g_player.crewHealth < 11)
        strcat(text, "Sickly");
    else if (g_player.crewHealth < 27)
        strcat(text, "very Poor");
    else if (g_player.crewHealth < 43)
        strcat(text, "Poor");
    else if (g_player.crewHealth < 59)
        strcat(text, "Mediocre");
    else if (g_player.crewHealth < 75)
        strcat(text, "good");
    else if (g_player.crewHealth < 91)
        strcat(text, "very good");
    else if (g_player.crewHealth < 101)
        strcat(text, "excellent");
    DrawText(text, g_messageArea, g_drawSurface, 0x1e, 0x8d, 0, 0);
    strcpy(text, "Morale:");
    strcat(text, " ");
    if (g_player.morale < 11)
        strcat(text, "Mutinous");
    else if (g_player.morale < 27)
        strcat(text, "Very Low");
    else if (g_player.morale < 43)
        strcat(text, "Low");
    else if (g_player.morale < 59)
        strcat(text, "Mediocre");
    else if (g_player.morale < 75)
        strcat(text, "High");
    else if (g_player.morale < 91)
        strcat(text, "Very High");
    else if (g_player.morale < 101)
        strcat(text, "Excellent");
    DrawText(text, g_messageArea, g_drawSurface, 0xa3, 0x8d, 0, 0);
    UpdateRateTotalsUnk();
    strcpy(months, "Months");
    SingularizeWord(months, g_player.hudNumberUnk);
    sprintf(text, "%d %s", g_player.hudNumberUnk, months);
    DrawText(text, g_messageArea, g_drawSurface, 0x99, 0x39, 0, 0);
    strcpy(months, "Months");
    SingularizeWord(months, g_player.hudNumber1Unk);
    sprintf(text, "%d %s", g_player.hudNumber1Unk, months);
    DrawText(text, g_messageArea, g_drawSurface, 0x99, 0x73, 0, 0);
    strcpy(months, "Months");
    SingularizeWord(months, g_player.hudNumber2Unk);
    sprintf(text, "%d %s", g_player.hudNumber2Unk, months);
    DrawText(text, g_messageArea, g_drawSurface, 0xe, 0x39, 0, 0);
    strcpy(months, "Months");
    SingularizeWord(months, g_player.hudNumber3Unk);
    sprintf(text, "%d %s", g_player.hudNumber3Unk, months);
    DrawText(text, g_messageArea, g_drawSurface, 0xe, 0x73, 0, 0);
    DrawSmallPanel(0x88, 0x99, 6, 2, 3);
    DrawText("DONE", g_smallFont, g_drawSurface, 0x8e, 0x9f, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x0005E34C */
char ClampRationLevels(void)
{
    char changed;
    int crew;

    changed = 0;
    crew = g_player.apprenticeCount + (g_player.soldierCount + g_player.sailorCount);
    if (crew == 0) {
        g_player.waterRation = 0;
        g_player.meatRation = 0;
        g_player.rumRation = 0;
        g_player.fruitRation = 0;
        return 0;
    }
    if (g_player.waterRation * crew / 2 > g_player.water) {
        g_player.waterRation = g_player.water / crew;
        changed = 1;
    }
    if (g_player.meatRation * crew / 2 > g_player.meat) {
        g_player.meatRation = g_player.meat / crew;
        changed = 1;
    }
    if (g_player.rumRation * crew / 2 > g_player.rum) {
        g_player.rumRation = g_player.rum / crew;
        changed = 1;
    }
    if (g_player.fruitRation * crew / 2 > g_player.fruitStock) {
        g_player.fruitRation = g_player.fruitStock / crew;
        changed = 1;
    }
    return changed;
}

/* FUNCTION: HST 0x0005E45A */
void UpdateRationLevels(void)
{
    int meatLimit;
    int rumLimit;
    int crew;
    int waterLimit;
    int fruitLimit;

    crew = g_player.apprenticeCount + (g_player.soldierCount + g_player.sailorCount);
    if (crew == 0) {
        g_player.waterRation = 0;
        g_player.meatRation = 0;
        g_player.rumRation = 0;
        g_player.fruitRation = 0;
        return;
    }
    waterLimit = g_player.water * 2 / crew;
    meatLimit = g_player.meat * 2 / crew;
    rumLimit = g_player.rum * 2 / crew;
    fruitLimit = g_player.fruitStock * 2 / crew;
    if (waterLimit > g_player.waterRationSetting)
        g_player.waterRation = g_player.waterRationSetting;
    else
        g_player.waterRation = waterLimit;
    if (g_player.meatRationSetting < meatLimit)
        g_player.meatRation = g_player.meatRationSetting;
    else
        g_player.meatRation = meatLimit;
    if (g_player.rumRationSetting < rumLimit)
        g_player.rumRation = g_player.rumRationSetting;
    else
        g_player.rumRation = rumLimit;
    if (fruitLimit > g_player.fruitRationSetting)
        g_player.fruitRation = g_player.fruitRationSetting;
    else
        g_player.fruitRation = fruitLimit;
}

/* FUNCTION: HST 0x0005E567 */
void RunRationsScreen(void)
{
    ClampRationLevels();
    DrawRationsScreen();
    if (g_player.crewHealth < 43 && g_player.morale > 42)
        PlayDigiClip("pv18.raw", g_player.nation);
    else if (g_player.crewHealth > 42 && g_player.morale < 43)
        PlayDigiClip("pv19.raw", g_player.nation);
    else if (g_player.crewHealth < 43 && g_player.morale < 43)
        PlayDigiClip("pv20.raw", g_player.nation);
    for (;;) {
        HW_IDLE();
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld == 0)
            continue;
        if (g_mouseXInt > 136 && g_mouseYInt > 153 && g_mouseXInt < 184 && g_mouseYInt < 169 && g_buttonHeld == 0) {
            g_buttonHeld = 1;
            DrawSmallPanel(136, 153, 6, 2, 3);
            DrawText("DONE", g_smallFont, g_drawSurface, 142, 159, 0, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            DrawRationsScreen();
            CopySurface(g_sceneImage, g_drawSurface);
            ShowSurface(g_drawSurface);
            return;
        }
        if (g_mouseXInt > 58 && g_mouseYInt > 30 && g_mouseXInt < 74 && g_mouseYInt < 46) {
            g_buttonHeld = 1;
            DrawSmallPanel(58, 30, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 64, 36, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.waterRation > 0)
                g_player.waterRation--;
            g_player.waterRationSetting = g_player.waterRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 74 && g_mouseYInt > 30 && g_mouseXInt < 90 && g_mouseYInt < 46) {
            g_buttonHeld = 1;
            DrawSmallPanel(74, 30, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 80, 36, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.waterRation < 3)
                g_player.waterRation++;
            if (ClampRationLevels() == 0)
                g_player.waterRationSetting = g_player.waterRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 193 && g_mouseYInt > 30 && g_mouseXInt < 209 && g_mouseYInt < 46) {
            g_buttonHeld = 1;
            DrawSmallPanel(193, 30, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 199, 36, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.meatRation > 0)
                g_player.meatRation--;
            g_player.meatRationSetting = g_player.meatRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 209 && g_mouseYInt > 30 && g_mouseXInt < 225 && g_mouseYInt < 46) {
            g_buttonHeld = 1;
            DrawSmallPanel(209, 30, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 215, 36, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.meatRation < 3)
                g_player.meatRation++;
            if (ClampRationLevels() == 0)
                g_player.meatRationSetting = g_player.meatRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 58 && g_mouseYInt > 87 && g_mouseXInt < 74 && g_mouseYInt < 103) {
            g_buttonHeld = 1;
            DrawSmallPanel(58, 87, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 64, 93, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.rumRation > 0)
                g_player.rumRation--;
            g_player.rumRationSetting = g_player.rumRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 74 && g_mouseYInt > 87 && g_mouseXInt < 90 && g_mouseYInt < 103) {
            g_buttonHeld = 1;
            DrawSmallPanel(74, 87, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 80, 93, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.rumRation < 3)
                g_player.rumRation++;
            if (ClampRationLevels() == 0)
                g_player.rumRationSetting = g_player.rumRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 193 && g_mouseYInt > 87 && g_mouseXInt < 209 && g_mouseYInt < 103) {
            g_buttonHeld = 1;
            DrawSmallPanel(193, 87, 2, 2, 4);
            DrawTextInColor(0x2c, "<", g_smallFont, g_drawSurface, 199, 93, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.fruitRation > 0)
                g_player.fruitRation--;
            g_player.fruitRationSetting = g_player.fruitRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else if (g_mouseXInt > 209 && g_mouseYInt > 87 && g_mouseXInt < 225 && g_mouseYInt < 103) {
            g_buttonHeld = 1;
            DrawSmallPanel(209, 87, 2, 2, 4);
            DrawTextInColor(0x2c, ">", g_smallFont, g_drawSurface, 215, 93, NULL, 0);
            ShowSurface(g_drawSurface);
            delay(50);
            if (g_player.fruitRation < 3)
                g_player.fruitRation++;
            if (ClampRationLevels() == 0)
                g_player.fruitRationSetting = g_player.fruitRation;
            DrawRationsScreen();
            delay(g_scrollDelay);
        } else {
            g_buttonHeld = 1;
        }
    }
}

/* FUNCTION: HST 0x0005EC8E */
void ShowCurrentRationsMessage(void)
{
    DrawPanel(0, 0, 20, 3, 1);
    DrawText("You do not have enough supplies to meet", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("your current rations!", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    PlayDigiClip("pv21.raw", g_player.nation);
    WaitForDoneButton(200, 20);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005ED14 */
void ShowCrewComplaintMessage(void)
{
    DrawPanel(0, 0, 20, 5, 1);
    DrawText("Your first mate reports that there are", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("complaints among the crew. 'It may only", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    DrawText("be talk, sir, but I am worried.'", g_messageArea, g_drawSurface, 10, 30, 0, 0);
    PlayDigiClip("pv22.raw", g_player.nation);
    WaitForDoneButton(200, 40);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005EDC4 */
void ShowNextRationsMessage(void)
{
    DrawPanel(0, 0, 20, 3, 1);
    DrawText("You do not have enough supplies to meet", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("next month's rations!", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    PlayDigiClip("pv23.raw", g_player.nation);
    WaitForDoneButton(200, 20);
    CloseSoundStream();
}

/* FUNCTION: HST 0x0005EE3B */
void ShowMutinyMessage(void)
{
    DrawPanel(0, 0, 20, 6, 1);
    DrawText("Your first mate is alarmed. 'There is open", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("talk of mutiny among the crew. I plead", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    DrawText("with you to do something, before you are", g_messageArea, g_drawSurface, 10, 30, 0, 0);
    DrawText("cast from this ship!'", g_messageArea, g_drawSurface, 10, 40, 0, 0);
    PlayDigiClip("pv24.raw", g_player.nation);
    WaitForDoneButton(200, 50);
    CloseSoundStream();
}
