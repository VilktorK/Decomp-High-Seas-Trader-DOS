/* Part p623C8 of the area game: the save and load screens. SaveGame writes the game state to game<slot>.sav,
 * LoadGame reads it back, and DrawSaveSlots and DrawLoadSlots draw the list of twelve slots. The original is the
 * code at 0x623C8 to 0x636B5.
 */
#include <stdio.h>
#include "disk.h"

/* ReloadShipPicture (0x60F90) reads its argument as a full EAX (mov ecx, eax, then cmp eax, 1 and cmp eax, 2), so
 * the header declares it int. LoadGame passes the int global g_sellSumIndex as it is (mov eax, ebx at 0x6305E).
 */
#include "hst.h"

/* The DISK_ unit follows the data: DISK_*32 for int and float values, DISK_*8 for char data and for records with
 * mixed fields (those are written as bytes). */

/* FUNCTION: HST 0x000623C8 */
void SaveGame(char *saveName, char slot)
{
    char path[16];

    sprintf(path, "game%d.sav", slot);
    g_saveFile = fopen(path, "wb");
    DISK_WRITE8(saveName, 0x20, 1, g_saveFile);
    DISK_WRITE8(&g_departurePortUnk, 1, 1, g_saveFile);
    DISK_WRITE32(g_nationHostileMonthsUnk, 0x18, 1, g_saveFile);
    DISK_WRITE32(&g_currentPort, 4, 1, g_saveFile);
    DISK_WRITE8(g_portEvents, 0x18, 1, g_saveFile);
    DISK_WRITE8(g_relationTableUnk, 0x24, 1, g_saveFile);
    DISK_WRITE8(g_eventKindSeenUnk, 8, 1, g_saveFile);
    DISK_WRITE8(g_eventSlots, 0x3c, 1, g_saveFile);
    DISK_WRITE32(&g_goldBarHeight, 4, 1, g_saveFile);
    DISK_WRITE32(&g_viewHeading, 4, 1, g_saveFile);
    DISK_WRITE32(&g_playerHeading, 4, 1, g_saveFile);
    DISK_WRITE32(&g_turnTicks, 4, 1, g_saveFile);
    DISK_WRITE8(&g_voyageViewIndex, 1, 1, g_saveFile);
    DISK_WRITE32(&g_playerX, 4, 1, g_saveFile);
    DISK_WRITE32(&g_playerY, 4, 1, g_saveFile);
    DISK_WRITE32(&g_playerFineX, 4, 1, g_saveFile);
    DISK_WRITE32(&g_playerFineY, 4, 1, g_saveFile);
    DISK_WRITE8(&g_stormActive, 1, 1, g_saveFile);
    DISK_WRITE32(&g_windSpeed, 4, 1, g_saveFile);
    DISK_WRITE32(&g_windDirection, 4, 1, g_saveFile);
    DISK_WRITE8(g_blockA39FCUnk, 0xf8, 1, g_saveFile);
    DISK_WRITE8(g_visibleObjects, 0x60, 1, g_saveFile);
    DISK_WRITE8(&g_activeShipCount, 1, 1, g_saveFile);
    DISK_WRITE8(&g_isSailingUnk, 1, 1, g_saveFile);
    DISK_WRITE8(&g_windLevelUnk, 1, 1, g_saveFile);
    DISK_WRITE8(g_savedTextUnk, 5, 1, g_saveFile);
    DISK_WRITE32(&g_scrollSpeed, 4, 1, g_saveFile);
    DISK_WRITE8(&g_routeIndexUnk, 1, 1, g_saveFile);
    DISK_WRITE32(&g_gameYear, 4, 1, g_saveFile);
    DISK_WRITE8(&g_month, 1, 1, g_saveFile);
    DISK_WRITE32(&g_priceScaleUnk, 4, 1, g_saveFile);
    DISK_WRITE32(&g_outfitPriceUnk, 4, 1, g_saveFile);
    DISK_WRITE8(&g_hasRoute, 1, 1, g_saveFile);
    DISK_WRITE8(&g_windOptionUnk, 1, 1, g_saveFile);
    DISK_WRITE8(g_nationRelation, 0x14, 1, g_saveFile);
    DISK_WRITE8(g_lastNationRelation, 0x14, 1, g_saveFile);
    DISK_WRITE8(&g_lastNewsMonth, 1, 1, g_saveFile);
    DISK_WRITE32(&g_lastNewsYear, 4, 1, g_saveFile);
    DISK_WRITE8(&g_encounter.active, 9, 1, g_saveFile);
    DISK_WRITE8(g_ships, 0x754, 1, g_saveFile);
    DISK_WRITE8(g_pairMatrixUnk, 0x24, 1, g_saveFile);
    DISK_WRITE8(g_bankAccounts, 0x1e, 1, g_saveFile);
    DISK_WRITE8(g_portInfos, 0xb24, 1, g_saveFile);
    DISK_WRITE8(g_tavernPeople, 0x12, 1, g_saveFile);
    DISK_WRITE8(g_helmsmen, 0x19, 1, g_saveFile);
    DISK_WRITE8(g_passengers, 0x50, 1, g_saveFile);
    DISK_WRITE8(g_passengerOffers, 0x22, 1, g_saveFile);
    DISK_WRITE8(g_shipOffers, 0x290, 1, g_saveFile);
    DISK_WRITE8(g_ports, 0x7db2, 1, g_saveFile);
    DISK_WRITE32(&g_goodTotals.supply[0], 0x78, 1, g_saveFile);
    DISK_WRITE8(&g_commission.shipType, 0x3a, 1, g_saveFile);
    DISK_WRITE8(&g_player.lastCellX, 0x35b, 1, g_saveFile);
    DISK_WRITE8(g_ledgers, 0x78, 1, g_saveFile);
    DISK_WRITE8(g_playerBatteries, 0x68, 1, g_saveFile);
    DISK_WRITE8(&g_portRecordsUnk.valueUnk, 0x40d, 1, g_saveFile);
    DISK_WRITE8(g_unchartedZones, 0xf0, 1, g_saveFile);
    DISK_WRITE8(g_chartMarkers, 0x4b0, 1, g_saveFile);
    DISK_WRITE8(g_charts, 0x2d0, 1, g_saveFile);
    DISK_WRITE32(&g_goodAvgPrice[0], 0x3c, 1, g_saveFile);
    DISK_WRITE8(g_gossipMessages, 0x1b58, 1, g_saveFile);
    fclose(g_saveFile);
}

/* FUNCTION: HST 0x00062A00 */
void LoadGame(char slot)
{
    char path[16];
    char header[32];

    sprintf(path, "game%d.sav", slot);
    g_saveFile = fopen(path, "rb");
    DISK_READ8(header, 0x20, 1, g_saveFile);
    DISK_READ8(&g_departurePortUnk, 1, 1, g_saveFile);
    DISK_READ32(g_nationHostileMonthsUnk, 0x18, 1, g_saveFile);
    DISK_READ32(&g_currentPort, 4, 1, g_saveFile);
    DISK_READ8(g_portEvents, 0x18, 1, g_saveFile);
    DISK_READ8(g_relationTableUnk, 0x24, 1, g_saveFile);
    DISK_READ8(g_eventKindSeenUnk, 8, 1, g_saveFile);
    DISK_READ8(g_eventSlots, 0x3c, 1, g_saveFile);
    DISK_READ32(&g_goldBarHeight, 4, 1, g_saveFile);
    DISK_READ32(&g_viewHeading, 4, 1, g_saveFile);
    DISK_READ32(&g_playerHeading, 4, 1, g_saveFile);
    DISK_READ32(&g_turnTicks, 4, 1, g_saveFile);
    DISK_READ8(&g_voyageViewIndex, 1, 1, g_saveFile);
    DISK_READ32(&g_playerX, 4, 1, g_saveFile);
    DISK_READ32(&g_playerY, 4, 1, g_saveFile);
    DISK_READ32(&g_playerFineX, 4, 1, g_saveFile);
    DISK_READ32(&g_playerFineY, 4, 1, g_saveFile);
    DISK_READ8(&g_stormActive, 1, 1, g_saveFile);
    DISK_READ32(&g_windSpeed, 4, 1, g_saveFile);
    DISK_READ32(&g_windDirection, 4, 1, g_saveFile);
    DISK_READ8(g_blockA39FCUnk, 0xf8, 1, g_saveFile);
    DISK_READ8(g_visibleObjects, 0x60, 1, g_saveFile);
    DISK_READ8(&g_activeShipCount, 1, 1, g_saveFile);
    DISK_READ8(&g_isSailingUnk, 1, 1, g_saveFile);
    DISK_READ8(&g_windLevelUnk, 1, 1, g_saveFile);
    DISK_READ8(g_savedTextUnk, 5, 1, g_saveFile);
    DISK_READ32(&g_scrollSpeed, 4, 1, g_saveFile);
    DISK_READ8(&g_routeIndexUnk, 1, 1, g_saveFile);
    DISK_READ32(&g_gameYear, 4, 1, g_saveFile);
    DISK_READ8(&g_month, 1, 1, g_saveFile);
    DISK_READ32(&g_priceScaleUnk, 4, 1, g_saveFile);
    DISK_READ32(&g_outfitPriceUnk, 4, 1, g_saveFile);
    DISK_READ8(&g_hasRoute, 1, 1, g_saveFile);
    DISK_READ8(&g_windOptionUnk, 1, 1, g_saveFile);
    DISK_READ8(g_nationRelation, 0x14, 1, g_saveFile);
    DISK_READ8(g_lastNationRelation, 0x14, 1, g_saveFile);
    DISK_READ8(&g_lastNewsMonth, 1, 1, g_saveFile);
    DISK_READ32(&g_lastNewsYear, 4, 1, g_saveFile);
    DISK_READ8(&g_encounter.active, 9, 1, g_saveFile);
    DISK_READ8(g_ships, 0x754, 1, g_saveFile);
    DISK_READ8(g_pairMatrixUnk, 0x24, 1, g_saveFile);
    DISK_READ8(g_bankAccounts, 0x1e, 1, g_saveFile);
    DISK_READ8(g_portInfos, 0xb24, 1, g_saveFile);
    DISK_READ8(g_tavernPeople, 0x12, 1, g_saveFile);
    DISK_READ8(g_helmsmen, 0x19, 1, g_saveFile);
    DISK_READ8(g_passengers, 0x50, 1, g_saveFile);
    DISK_READ8(g_passengerOffers, 0x22, 1, g_saveFile);
    DISK_READ8(g_shipOffers, 0x290, 1, g_saveFile);
    DISK_READ8(g_ports, 0x7db2, 1, g_saveFile);
    DISK_READ32(&g_goodTotals.supply[0], 0x78, 1, g_saveFile);
    DISK_READ8(&g_commission.shipType, 0x3a, 1, g_saveFile);
    DISK_READ8(&g_player.lastCellX, 0x35b, 1, g_saveFile);
    DISK_READ8(g_ledgers, 0x78, 1, g_saveFile);
    DISK_READ8(g_playerBatteries, 0x68, 1, g_saveFile);
    DISK_READ8(&g_portRecordsUnk.valueUnk, 0x40d, 1, g_saveFile);
    DISK_READ8(g_unchartedZones, 0xf0, 1, g_saveFile);
    DISK_READ8(g_chartMarkers, 0x4b0, 1, g_saveFile);
    DISK_READ8(g_charts, 0x2d0, 1, g_saveFile);
    DISK_READ32(&g_goodAvgPrice[0], 0x3c, 1, g_saveFile);
    DISK_READ8(g_gossipMessages, 0x1b58, 1, g_saveFile);
    fclose(g_saveFile);
    /* "3 > g_sellSumIndex" and not "g_sellSumIndex < 3": the second drops the jump to the test that the original
     * keeps at the start of the loop. */
    for (g_sellSumIndex = 0; 3 > g_sellSumIndex; g_sellSumIndex++) {
        if (-1 < g_ships[g_sellSumIndex].shipType)
            ReloadShipPicture(g_sellSumIndex);
    }
    DrawShipPanel();
    g_playerMaxCannonsPerBattery = g_shipClasses[g_player.shipType].maxCannonsPerBattery;
    if (-1 < g_commission.shipType)
        g_shipOnOrder = 1;
    UpdateArtPrice();
}

/* FUNCTION: HST 0x000630BF */
void DrawSaveSlots(int selectedSlot, char *slotUsed, char *slotNames)
{
    int i;
    char label[3];
    char slot;

    CopySurface(g_sceneImage, g_drawSurface);
    DrawText("Select Save Position", g_textFont, g_drawSurface, 0x71, 0xe, 0, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x1c, 0x11a, 0x28, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x28, 0x11a, 0x34, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x34, 0x11a, 0x40, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x40, 0x11a, 0x4c, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x4c, 0x11a, 0x58, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x58, 0x11a, 0x64, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x64, 0x11a, 0x70, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x70, 0x11a, 0x7c, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x7c, 0x11a, 0x88, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x88, 0x11a, 0x94, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x94, 0x11a, 0xa0, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0xa0, 0x11a, 0xac, 0x1d, 0);
    for (slot = 0; slot < 12; slot++) {
        i = slot;
        sprintf(label, "%d", i + 1);
        DrawText(label, g_textFont, g_drawSurface, 0x19, i * 12 + 30, 0, 0);
        if (slotUsed[i] == 1)
            DrawText(slotNames + i * 32, g_textFont, g_drawSurface, 0x28, i * 12 + 30, 0, 0);
    }
    if (selectedSlot != -1)
        DrawSurfaceRectOutline(g_drawSurface, 0x26, selectedSlot * 12 + 0x1c, 0x11a,
                               selectedSlot * 12 + 0x28, 0xc, 0);
    DrawSmallPanel(0x76, 0xb4, 0xc, 2, 1);
    DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0x9b, 0xba, 0, 0);
    CopySurface(g_drawSurface, g_sceneImage);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x000633A5 */
void DrawLoadSlots(int selectedSlot, char *slotUsed, char *slotNames)
{
    char label[3];
    int i;

    CopySurface(g_sceneImage, g_drawSurface);
    DrawText("Load Game", g_textFont, g_drawSurface, 0x71, 0xe, 0, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x1c, 0x11a, 0x28, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x28, 0x11a, 0x34, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x34, 0x11a, 0x40, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x40, 0x11a, 0x4c, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x4c, 0x11a, 0x58, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x58, 0x11a, 0x64, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x64, 0x11a, 0x70, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x70, 0x11a, 0x7c, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x7c, 0x11a, 0x88, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x88, 0x11a, 0x94, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0x94, 0x11a, 0xa0, 0x1d, 0);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, 0xa0, 0x11a, 0xac, 0x1d, 0);
    i = 0;
    do {
        sprintf(label, "%d", i + 1);
        DrawText(label, g_textFont, g_drawSurface, 0x19, i * 12 + 30, 0, 0);
        if (slotUsed[i] == 1)
            DrawText(slotNames + i * 32, g_textFont, g_drawSurface, 0x28, i * 12 + 30, 0, 0);
        i++;
    } while (i < 12);
    DrawSurfaceRectOutline(g_drawSurface, 0x26, selectedSlot * 12 + 0x1c, 0x11a,
                           selectedSlot * 12 + 0x28, 0xc, 0);
    DrawSmallPanel(0x76, 0xb4, 6, 2, 1);
    DrawTextInColor(0x20, "LOAD", g_smallFont, g_drawSurface, 0x7c, 0xba, 0, 0);
    DrawSmallPanel(0xa6, 0xb4, 6, 2, 1);
    DrawTextInColor(0x20, "CANCEL", g_smallFont, g_drawSurface, 0xac, 0xba, 0, 0);
    CopySurface(g_drawSurface, g_sceneImage);
    ShowSurface(g_drawSurface);
}
