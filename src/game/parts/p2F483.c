/* Part p2F483 of the area game: the cannon fire by group, the damage meters of a ship, the cannon status
 * panel and the reveal of the ports near the player. The original is the code at 0x2F483 to 0x2FB5C.
 */
#include "hst.h"

/* FUNCTION: HST 0x0002F483 */
void FireCannonGroup(char group)
{
    if (group > -1 && group < 8)
        FireCannonBattery(group);
    if (group == 8) {
        FireCannonBattery(0);
        FireCannonBattery(1);
    }
    if (group == 9) {
        FireCannonBattery(2);
        FireCannonBattery(3);
    }
    if (group == 10) {
        FireCannonBattery(4);
        FireCannonBattery(5);
    }
    if (group == 11) {
        FireCannonBattery(6);
        FireCannonBattery(7);
    }
    if (group == 12) {
        FireCannonBattery(0);
        FireCannonBattery(1);
        FireCannonBattery(2);
        FireCannonBattery(3);
    }
    if (group == 13) {
        FireCannonBattery(4);
        FireCannonBattery(5);
        FireCannonBattery(6);
        FireCannonBattery(7);
    }
}

/* FUNCTION: HST 0x0002F744 */
void DrawShipDamage(int shipIndex)
{
    int damage;
    int condition;
    int hitSpots[12][3] = {{0, 282, 131}, {1, 267, 134}, {0, 267, 150}, {0, 267, 163}, {0, 267, 176}, {1, 267, 188},
                           {2, 277, 197}, {2, 309, 188}, {0, 317, 176}, {0, 317, 163}, {0, 317, 150}, {3, 300, 134}};
    int wearSpots[12][3] = {{8, 290, 144}, {9, 285, 146}, {10, 285, 151}, {10, 285, 163}, {10, 285, 175},
                            {11, 285, 187}, {12, 291, 194}, {13, 296, 187}, {10, 299, 175}, {10, 299, 163},
                            {10, 299, 151}, {14, 293, 146}};
    /* never used */
    int gunSpots[8][3] = {{3, 307, 150}, {3, 307, 162}, {3, 307, 174}, {3, 307, 186},
                          {4, 270, 150}, {4, 270, 162}, {4, 270, 174}, {4, 270, 186}};
    int condSpots[3][3] = {{6, 288, 151}, {6, 288, 163}, {6, 288, 175}};
    int mastSpots[3][3] = {{7, 292, 158}, {7, 292, 170}, {7, 292, 182}};
    int level;
    int i;

    for (i = 0; i < 12; i++) {
        if (g_ships[shipIndex].sectorHitUnk[i] > 0) {
            damage = g_ships[shipIndex].sectorHitUnk[i];
            level = GetDamageLevel(damage);
            if (i == 0 || i == 1 || i == 6 || i == 11)
                PutSprite(hitSpots[i][0] + level * 4, g_damageSpritesUnk, g_drawSurface,
                          hitSpots[i][1], hitSpots[i][2], NULL);
            else
                PutSprite(hitSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                          hitSpots[i][1], hitSpots[i][2], NULL);
        }
    }
    for (i = 0; i < 12; i++) {
        if (g_ships[shipIndex].sectorWearUnk[i] > 0) {
            damage = g_ships[shipIndex].sectorWearUnk[i];
            level = GetDamageLevel(damage);
            PutSprite(wearSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                      wearSpots[i][1], wearSpots[i][2], NULL);
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_ships[shipIndex].conditionUnk[i] > 0) {
            condition = g_ships[shipIndex].conditionUnk[i];
            level = GetDamageLevel(condition);
            PutSprite(condSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                      condSpots[i][1], condSpots[i][2], NULL);
        }
    }
    for (i = 0; i < 3; i++) {
        if (g_ships[shipIndex].mastDamage[i] > 0) {
            level = GetDamageLevel(g_ships[shipIndex].mastDamage[i]);
            PutSprite(mastSpots[i][0] + level * 15, g_meterSpritesUnk, g_drawSurface,
                      mastSpots[i][1], mastSpots[i][2], NULL);
        }
    }
    ShowSurface(g_drawSurface);
}

/* The entry for a char index. It stands behind DrawShipDamage: the compiler then moves the first block of
 * DrawShipDamage behind it and leaves the call out, which gives the original's layout. */
/* FUNCTION: HST 0x0002F737 */
void DrawShipDamageChar(char shipIndex)
{
    DrawShipDamage(shipIndex);
}

/* FUNCTION: HST 0x0002F827 */
void CheckShipAltSpeedUnk(void)
{
    char shipIndex;
    char found;

    found = 0;
    for (shipIndex = 0; shipIndex < 3; shipIndex++) {
        if (g_ships[shipIndex].shipType != -1 && g_ships[shipIndex].useAltSpeedUnk == 1)
            found = 1;
    }
    if (found != 0)
        ReplaceLostShip(1);
}

/* FUNCTION: HST 0x0002F882 */
void DrawCannonStatus(void)
{
    DrawCannonBatteries();
    CopySurfaceRect(g_panelImageUnk, 0x27, 0x8a, 7, 0x29, g_drawSurface, 0x27, 0x8a);
    CopySurfaceRect(g_panelImageUnk, 0x55, 0x8a, 7, 0x29, g_drawSurface, 0x55, 0x8a);
    if (g_playerBatteries[4].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x27, 0x8a, NULL);
    if (g_playerBatteries[5].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x27, 0x94, NULL);
    if (g_playerBatteries[6].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x27, 0x9e, NULL);
    if (g_playerBatteries[7].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x27, 0xa8, NULL);
    if (g_playerBatteries[0].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x55, 0x8a, NULL);
    if (g_playerBatteries[1].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x55, 0x94, NULL);
    if (g_playerBatteries[2].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x55, 0x9e, NULL);
    if (g_playerBatteries[3].manned != 0)
        PutSprite(1, g_cannonSprites, g_drawSurface, 0x55, 0xa8, NULL);
}

/* FUNCTION: HST 0x0002FA42 */
void RevealNearbyPorts(void)
{
    int cellY;
    int cellX;
    int i;

    cellX = g_playerX >> 6;
    cellY = g_playerY >> 6;
    for (i = 0; i < 30; i++) {
        if (cellX > g_portRecordsUnk.reveals[i].mapX - 2 && cellY > g_portRecordsUnk.reveals[i].mapY - 2
            && cellX < g_portRecordsUnk.reveals[i].mapX + 2 && cellY < g_portRecordsUnk.reveals[i].mapY + 2
            && g_portRecordsUnk.reveals[i].revealed == 0
            && HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) == 0x15) {
            g_portRecordsUnk.reveals[i].revealed = 1;
            break;
        }
    }
    for (i = 30; i < 60; i++) {
        if (cellX > g_portRecordsUnk.reveals[i].mapX - 2 && cellY > g_portRecordsUnk.reveals[i].mapY - 2
            && cellX < g_portRecordsUnk.reveals[i].mapX + 2 && cellY < g_portRecordsUnk.reveals[i].mapY + 2
            && g_portRecordsUnk.reveals[i].revealed == 0
            && HW_SEA_CELL(g_playerX >> 6, g_playerY >> 6) == 0x16) {
            g_portRecordsUnk.reveals[i].revealed = 1;
            return;
        }
    }
}
