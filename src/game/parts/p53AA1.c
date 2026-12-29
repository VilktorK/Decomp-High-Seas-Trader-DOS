/* Part p53AA1. */
#include <conio.h>
#include <dos.h>
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x00053AA1 */
void FireCannonBatteryAtShip(int shipIndex, int distance, char sector, char battery)
{
    char i;
    char cannonType;
    int hits;
    int ammo;
    int needed;
    HwFloat ratio;
    float scale;
    float typeFactor;

    scale = 1.0;
    if (g_player.ammoType == 0)
        ammo = g_player.roundAmmo;
    else if (g_player.ammoType == 1)
        ammo = g_player.chainAmmo;
    else
        ammo = g_player.grapeAmmo;
    cannonType = g_playerBatteries[battery].cannonTypeUnk;
    if (g_playerBatteries[battery].cannonTypeUnk == -1)
        return;
    needed = g_cannonTypes[cannonType].ammoPerShot * g_playerBatteries[battery].gunCount;
    if (g_playerBatteries[battery].gunCount == 0)
        return;
    if (g_playerBatteries[battery].manned == 0)
        return;
    if (ammo < needed)
        return;
    g_volleyHits = 0;
    for (i = 0; i < g_playerBatteries[battery].gunCount; i++) {
        g_volleyHits += RandomBelow(g_cannonTypes[cannonType].hitsMax -
            g_cannonTypes[cannonType].hitsMin + 1) +
                g_cannonTypes[cannonType].hitsMin;
        if (g_player.ammoType == 0)
            g_player.roundAmmo -= g_cannonTypes[cannonType].ammoPerShot;
        else if (g_player.ammoType == 1)
            g_player.chainAmmo -= g_cannonTypes[cannonType].ammoPerShot;
        else
            g_player.grapeAmmo -= g_cannonTypes[cannonType].ammoPerShot;
    }
    if (g_player.roundAmmo < 1)
        g_player.roundAmmo = 0;
    if (g_player.chainAmmo < 1)
        g_player.chainAmmo = 0;
    if (g_player.grapeAmmo < 1)
        g_player.grapeAmmo = 0;
    g_volleyBaseHits = g_volleyHits;
    g_volleyRange = g_cannonTypes[cannonType].rangeCells;
    ratio = 1.0 - distance * 0.5 / g_volleyRange;
    if (ratio < 0.5)
        ratio = 0.5;
    HW_STORED(ratio);
    if (ratio > 1.0)
        ratio = 1.0;
    hits = g_volleyBaseHits * ratio;
    /* No default: a type above 5 leaves typeFactor unset, as the original does (its jump skips the store). */
    switch (g_ships[shipIndex].shipType) {
    case 0:
    case 1:
        typeFactor = 1.0;
        break;
    case 2:
    case 3:
        typeFactor = 0.75;
        break;
    case 4:
    case 5:
        typeFactor = 0.5;
        break;
    }
    hits = hits * typeFactor * scale;
    ApplyShotDamage(shipIndex, hits, sector);
    AssignShipCrew(shipIndex);
}

/* FUNCTION: HST 0x00053CFE */
void FireShipBatteryAtPlayer(char shipIndex, int distance, int playerSector, char battery)
{
    char cannonType;
    int hits;
    int needed;
    HwFloat ratio;
    float typeFactor;
    char i;
    int ammo;
    float scale;

    scale = 1.0;
    cannonType = g_ships[shipIndex].batteries[battery].cannonTypeUnk;
    if (cannonType == -1)
        return;
    if (g_ships[shipIndex].ammoType == 0)
        ammo = g_ships[shipIndex].roundAmmo;
    else if (g_ships[shipIndex].ammoType == 1)
        ammo = g_ships[shipIndex].chainAmmo;
    else
        ammo = g_ships[shipIndex].grapeAmmo;
    needed = g_cannonTypes[cannonType].ammoPerShot * g_ships[shipIndex].batteries[battery].gunCount;
    if (needed > ammo)
        return;
    if (g_ships[shipIndex].batteries[battery].gunCount == 0)
        return;
    g_volleyRange = g_cannonTypes[cannonType].rangeCells;
    g_volleyHits = 0;
    for (i = 0; i < g_ships[shipIndex].batteries[battery].gunCount; i++) {
        g_volleyHits += RandomBelow(g_cannonTypes[cannonType].hitsMax - g_cannonTypes[cannonType].hitsMin + 1) +
            g_cannonTypes[cannonType].hitsMin;
        if (g_ships[shipIndex].ammoType == 0)
            g_ships[shipIndex].roundAmmo -= g_cannonTypes[cannonType].ammoPerShot;
        else if (g_ships[shipIndex].ammoType == 1)
            g_ships[shipIndex].chainAmmo -= g_cannonTypes[cannonType].ammoPerShot;
        else
            g_ships[shipIndex].grapeAmmo -= g_cannonTypes[cannonType].ammoPerShot;
    }
    g_volleyBaseHits = g_volleyHits;
    ratio = 1.0 - distance * 0.5 / g_volleyRange;
    if (ratio < 0.5)
        ratio = 0.5;
    HW_STORED(ratio);
    if (ratio > 1.0)
        ratio = 1.0;
    hits = g_volleyBaseHits * ratio;
    /* No default: a type above 5 leaves typeFactor unset, as the original does. */
    switch (g_player.shipType) {
    case 0:
    case 1:
        typeFactor = 1.0;
        break;
    case 2:
    case 3:
        typeFactor = 0.75;
        break;
    case 4:
    case 5:
        typeFactor = 0.5;
        break;
    }
    hits = hits * typeFactor * scale;
    /* The original passes two arguments. The callee reads EBX, which still holds i, as the attacker. */
    HW_SHORT_CALL(ApplyPlayerShotDamage, hits, playerSector, i);
    AssignPlayerCrew();
}
