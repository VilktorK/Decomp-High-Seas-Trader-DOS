/* Part p520F8 of the area game: the battle status panel of a boarding fight (DrawBattleStatusPanel). It
 * redraws the scene, the buttons, the names and the crew, health, morale and small arms figures of the
 * player and of one ship, and the three crew bars on each side with the strength balance bar. The original
 * is the code at 0x520F8 to 0x52BF8.
 */
#include <stdio.h>
#include <string.h>
#include "hst.h"

/* FUNCTION: HST 0x000520F8 */
void DrawBattleStatusPanel(int shipIndex, char surrender)
{
    float bar;
    int playerStrength;
    char text[40];

    CopySurface(g_sceneImage, g_drawSurface);
    CopySurfaceRect(g_boardImage, 0, 0, 0x140, 0x5f, g_drawSurface, 0, 0x68);
    if (surrender == 0) {
        DrawText("retreat", g_textFont, g_drawSurface, 0x88, 0x81, NULL, 0);
    } else {
        DrawText("surrender", g_textFont, g_drawSurface, 0x86, 0x81, NULL, 0);
    }
    DrawText("pause", g_textFont, g_drawSurface, 0x8c, 0x99, NULL, 0);
    DrawText("auto", g_textFont, g_drawSurface, 0x90, 0xb1, NULL, 0);
    DrawText(g_player.shipName, g_textFont, g_drawSurface, 0x10, 0x7d, NULL, 0);

    /* A shipType above 5 (0xFF is the empty slot) copies nothing: the draw below shows what text held. */
    HW_LEFT_TEXT(text, g_leftShipText);
    switch (g_ships[shipIndex].shipType) {
    case 0:
        strcpy(text, "Fluyt");
        break;
    case 1:
        strcpy(text, "Corvette");
        break;
    case 2:
        strcpy(text, "Merchant");
        break;
    case 3:
        strcpy(text, "Frigate");
        break;
    case 4:
        strcpy(text, "East Indiaman");
        break;
    case 5:
        strcpy(text, "Fourth-Rate");
        break;
    }
    DrawText(text, g_textFont, g_drawSurface, 0xce, 0x7d, NULL, 0);

    sprintf(text, "%d", g_player.soldierCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0x6d, 0x96, NULL, 0);
    sprintf(text, "%d", g_player.sailorCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0x6d, 0x9d, NULL, 0);
    sprintf(text, "%d", g_player.apprenticeCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0x6d, 0xa4, NULL, 0);

    sprintf(text, "%d", g_ships[shipIndex].soldierCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0xc8, 0x96, NULL, 0);
    sprintf(text, "%d", g_ships[shipIndex].sailorCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0xc8, 0x9d, NULL, 0);
    sprintf(text, "%d", g_ships[shipIndex].apprenticeCount);
    DrawTextInColor(0x20, text, g_smallFont, g_drawSurface, 0xc8, 0xa4, NULL, 0);

    DrawText("Small Arms", g_textFont, g_drawSurface, 8, 0x8c, NULL, 0);
    DrawText("Morale:", g_textFont, g_drawSurface, 8, 0xab, NULL, 0);
    DrawText("Health:", g_textFont, g_drawSurface, 8, 0xb6, NULL, 0);
    DrawText("Small Arms", g_textFont, g_drawSurface, 0xc8, 0x8c, NULL, 0);
    DrawText("Morale:", g_textFont, g_drawSurface, 0xc8, 0xab, NULL, 0);
    DrawText("Health:", g_textFont, g_drawSurface, 0xc8, 0xb6, NULL, 0);

    DrawTextInColor(0x20, "SOL", g_smallFont, g_drawSurface, 0xa, 0x96, NULL, 0);
    DrawTextInColor(0x20, "SAIL", g_smallFont, g_drawSurface, 8, 0x9d, NULL, 0);
    DrawTextInColor(0x20, "APP", g_smallFont, g_drawSurface, 0xa, 0xa4, NULL, 0);
    DrawTextInColor(0x20, "SOL", g_smallFont, g_drawSurface, 0x12b, 0x96, NULL, 0);
    DrawTextInColor(0x20, "SAIL", g_smallFont, g_drawSurface, 0x12b, 0x9d, NULL, 0);
    DrawTextInColor(0x20, "APP", g_smallFont, g_drawSurface, 0x12b, 0xa4, NULL, 0);

    /* Morale words. Above 100 no word is copied, so the draw shows the text left from before (the original's
     * behaviour, kept on purpose). */
    if (g_player.morale < 11) {
        strcpy(text, "Mutinous");
    } else if (g_player.morale < 27) {
        strcpy(text, "Very Low");
    } else if (g_player.morale < 43) {
        strcpy(text, "Low");
    } else if (g_player.morale < 59) {
        strcpy(text, "Mediocre");
    } else if (g_player.morale < 75) {
        strcpy(text, "High");
    } else if (g_player.morale < 91) {
        strcpy(text, "Very High");
    } else if (g_player.morale < 101) {
        strcpy(text, "Excellent");
    }
    DrawText(text, g_textFont, g_drawSurface, 0x3c, 0xab, NULL, 0);

    if (g_ships[shipIndex].morale < 11) {
        strcpy(text, "Mutinous");
    } else if (g_ships[shipIndex].morale < 27) {
        strcpy(text, "Very Low");
    } else if (g_ships[shipIndex].morale < 43) {
        strcpy(text, "Low");
    } else if (g_ships[shipIndex].morale < 59) {
        strcpy(text, "Mediocre");
    } else if (g_ships[shipIndex].morale < 75) {
        strcpy(text, "High");
    } else if (g_ships[shipIndex].morale < 91) {
        strcpy(text, "Very High");
    } else if (g_ships[shipIndex].morale < 101) {
        strcpy(text, "Excellent");
    }
    DrawText(text, g_textFont, g_drawSurface, 0xfe, 0xab, NULL, 0);

    /* Health words, the same way (above 100 no word). */
    if (g_player.crewHealth < 11) {
        strcpy(text, "sickly");
    } else if (g_player.crewHealth < 27) {
        strcpy(text, "very Poor");
    } else if (g_player.crewHealth < 43) {
        strcpy(text, "Poor");
    } else if (g_player.crewHealth < 59) {
        strcpy(text, "Mediocre");
    } else if (g_player.crewHealth < 75) {
        strcpy(text, "good");
    } else if (g_player.crewHealth < 91) {
        strcpy(text, "very good");
    } else if (g_player.crewHealth < 101) {
        strcpy(text, "Excellent");
    }
    DrawText(text, g_textFont, g_drawSurface, 0x36, 0xb6, NULL, 0);

    if (g_ships[shipIndex].health < 11) {
        strcpy(text, "sickly");
    } else if (g_ships[shipIndex].health < 27) {
        strcpy(text, "very Poor");
    } else if (g_ships[shipIndex].health < 43) {
        strcpy(text, "Poor");
    } else if (g_ships[shipIndex].health < 59) {
        strcpy(text, "Mediocre");
    } else if (g_ships[shipIndex].health < 75) {
        strcpy(text, "good");
    } else if (g_ships[shipIndex].health < 91) {
        strcpy(text, "very good");
    } else if (g_ships[shipIndex].health < 101) {
        strcpy(text, "Excellent");
    }
    DrawText(text, g_textFont, g_drawSurface, 0xf8, 0xb6, NULL, 0);

    sprintf(text, "%d", g_player.smallArms);
    DrawText(text, g_textFont, g_drawSurface, 0x55, 0x8e, NULL, 0);
    sprintf(text, "%d", g_ships[shipIndex].smallArms);
    DrawText(text, g_textFont, g_drawSurface, 0x115, 0x8e, NULL, 0);

    /* Crew bars. A bar is drawn only when its length is not 0.0. The player's bars grow from x 0x18, the
     * ship's from x 214 + the bar value to x 0x128. 0.2733 is the original's double constant at 0x9395F. */
    bar = g_player.soldierCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, 0x18, 0x97, (int)bar + 0x18, 0x99, 1, NULL);
    }
    bar = g_player.sailorCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, 0x18, 0x9e, (int)bar + 0x18, 0xa0, 1, NULL);
    }
    bar = g_player.apprenticeCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, 0x18, 0xa5, (int)bar + 0x18, 0xa7, 1, NULL);
    }
    bar = 82.0 - g_ships[shipIndex].soldierCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, (int)(bar + 214.0f), 0x97, 0x128, 0x99, 8, NULL);
    }
    bar = 82.0 - g_ships[shipIndex].sailorCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, (int)(bar + 214.0f), 0x9e, 0x128, 0xa0, 8, NULL);
    }
    bar = 82.0 - g_ships[shipIndex].apprenticeCount * 0.2733;
    if (bar != 0.0) {
        FillSurfaceRect(g_drawSurface, (int)(bar + 214.0f), 0xa5, 0x128, 0xa7, 8, NULL);
    }

    /* The strength balance bar: the player's strength (soldiers count double) against the ship's and the
     * player's together, scaled to 306 pixels. */
    playerStrength = g_player.boardingApprenticeCount
        + ((g_player.soldierCount + g_player.boardingSoldierCount) * 2 + g_player.sailorCount + g_player.boardingSailorCount + g_player.apprenticeCount);
    bar = playerStrength * (306.0 / ((g_ships[shipIndex].soldierCount + g_ships[shipIndex].armedSoldierCount) * 2
        + g_ships[shipIndex].sailorCount + g_ships[shipIndex].armedSailorCount
        + g_ships[shipIndex].apprenticeCount + g_ships[shipIndex].armedApprenticeCount + playerStrength));
    FillSurfaceRect(g_drawSurface, 7, 0x6f, (int)bar + 7, 0x77, 1, NULL);

    DrawSurfaceLine(g_drawSurface, 0x1a, 0x6e, 0x1a, 0x79, 0xc, NULL);
    DrawSurfaceLine(g_drawSurface, 0x125, 0x6e, 0x125, 0x79, 0xc, NULL);
    ShowSurface(g_drawSurface);
}
