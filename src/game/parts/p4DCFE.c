/* Part p4DCFE of the area game: the start-of-game reset of the voyage, ship and sea state (ResetGameState). */
#include "hst.h"

/* The original returns whatever LoadPaletteFile left in EAX (nothing stores to EAX after that call), so the
 * function is void here: the call stays a statement. */
/* FUNCTION: HST 0x0004DCFE */
void ResetGameState(void)
{
    int i;

    g_turnTick = 0;
    g_voyageStop = 0;
    g_inVoyageLeg = 0;
    g_value9733CUnk = 0;
    g_viewHeading = 0x6E0;
    g_playerHeading = 0;
    g_turnTicks = 0;
    g_seaScrollUnk = 0;
    g_viewRightColumns = 0;
    g_seaBandRowUnk = 0;
    g_seaBandRow2Unk = 0x4B;
    g_voyageViewIndex = 0;
    g_value9735FUnk = 0;
    g_inCombat = 0;
    g_shipOnOrder = 0;
    g_leaveOutfit = 0;
    g_playerX = 0x7EC0;
    g_playerY = 0x2480;
    g_playerFineX = 0x7EC000;
    g_playerFineY = 0x248000;
    g_value97376Unk = 0;
    g_stormActive = 0;
    g_windSpeed = 0x14;
    g_windDirection = 0;
    for (i = 0; i < 3; i++) {
        g_ships[i].shipType = 0xFF;
        g_ships[i].useAltSpeedUnk = 0;
    }
    g_activeShipCount = 0;
    g_gameYear = 0x672;
    g_month = 0;
    g_encounter.active = 0;
    LoadLbm("calm.lbm", g_seaViewImage, 0);
    LoadPaletteFile(g_palette, "calm.pal");
    g_stormActive = 0;
    g_seaScreenDirty = 1;
}

/* Batteries 0 to 3 are side 0 and batteries 4 to 7 are side 1. Each side has its own loop, and each loop holds
 * the release. The two release blocks are equal, so Watcom 9.5b merges them into one copy: the original reaches
 * one copy at 0x4DE86 from both loops. The counter is a char: the original tests it with cmp cl, 4 and reads it
 * with movsx. An int counter gives other registers and a spilled shipIndex. The battery is indexed in each use,
 * not kept in a pointer: the pointer form gives other code. */
