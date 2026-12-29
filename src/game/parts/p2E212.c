/* Part p2E212 of the area game: the cannon and ship broadsides of a sea fight. It rolls whether a ray
 * from the player's ship hits an enemy ship (RollBroadsideHit), shows the ammunition message
 * (ShowAmmoMessage), and fires the player's batteries (FireCannonBattery) and an enemy ship's battery
 * (FireShipBattery). The original is the code at 0x2E212 to 0x2F482.
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hst.h"

/* FUNCTION: HST 0x0002E212 */
int RollBroadsideHit(int side, int maxSteps)
{
    char rel;
    char sector;
    char roll;
    char radius;

    if (side == 0) {
        CastSeaRay(g_leftAngleUnk, maxSteps);
        if (g_target.code > 99 && g_target.code < 0x6f) {
            rel = (g_playerHeading + 0x1e0) / 0xa0 + 1;
            sector = g_ships[g_target.code - 100].heading;
            sector = sector + (10 - rel);
            if (sector > 12)
                sector -= 12;
            if (sector < 1)
                sector += 12;
            sector--;
            roll = RandomBelow(0x20);
            if (sector > 5)
                radius = g_encounterRadiusUnk[sector - 6][g_ships[g_target.code - 100].shipType];
            else
                radius = g_encounterRadiusUnk[sector][g_ships[g_target.code - 100].shipType];
            if (roll > radius)
                return -1;
            return sector;
        }
    } else {
        CastSeaRay(g_rightAngleUnk, maxSteps);
        if (g_target.code > 99 && g_target.code < 0x6f) {
            rel = (g_playerHeading + 0x1e0) / 0xa0 + 1;
            sector = g_ships[g_target.code - 100].heading;
            sector = sector + (10 - rel);
            if (sector > 12)
                sector -= 12;
            if (sector < 1)
                sector += 12;
            sector--;
            roll = RandomBelow(0x20);
            if (sector > 5)
                radius = g_encounterRadiusUnk[sector - 6][g_ships[g_target.code - 100].shipType];
            else
                radius = g_encounterRadiusUnk[sector][g_ships[g_target.code - 100].shipType];
            if (roll > radius)
                return -1;
            return sector;
        }
    }
    return -1;
}

/* FUNCTION: HST 0x0002E410 */
void ShowAmmoMessage(char fromAmmoType, char toAmmoType)
{
    char toName[12];
    char fromName[12];
    char message[60];
    char *soundFile;
    int nation;

    if (toAmmoType == 3) {
        sprintf(message, "%s", "Out of ammo!");
        nation = g_player.nation;
        soundFile = "pv36.raw";
    } else {
        if (fromAmmoType == 0)
            strcpy(fromName, "Round");
        if (fromAmmoType == 1)
            strcpy(fromName, "Chain");
        if (fromAmmoType == 2)
            strcpy(fromName, "Grape");
        if (toAmmoType == 0)
            strcpy(toName, "Round");
        if (toAmmoType == 1)
            strcpy(toName, "Chain");
        if (toAmmoType == 2)
            strcpy(toName, "Grape");
        g_player.ammoType = toAmmoType;
        sprintf(message, "%s %s %s %s %s.", "Out of", fromName, "shot, switching to", toName, "shot");
        nation = g_player.nation;
        soundFile = "pv35.raw";
    }
    PlayDigiClip(soundFile, nation);
    DrawPanel(0, 0, 0x14, 3, 1);
    DrawText(message, g_messageArea, g_drawSurface, 10, 10, NULL, 0);
    WaitForDoneButton(0x88, 0x14);
}
/* FUNCTION: HST 0x0002E553 */
void FireCannonBattery(char battery)
{
    int needed;
    char cannonType;
    float moraleFactor;
    double dy;
    int dist;
    double dx;
    int sector;
    int ship;
    char shot;
    float volleyFactor;
    int hits;
    int dir;
    float typeFactor;
    int mapDx;
    float scale;
    char i;

    scale = 1.0;
    cannonType = g_playerBatteries[battery].cannonTypeUnk;
    needed = g_cannonTypes[cannonType].ammoPerShot;
    needed *= g_playerBatteries[battery].gunCount;
    if (g_player.ammoType == 0 && needed > g_player.roundAmmo) {
        if (needed <= g_player.chainAmmo)
            ShowAmmoMessage(0, 1);
        else if (needed <= g_player.grapeAmmo)
            ShowAmmoMessage(0, 2);
        else {
            g_player.ammoType = -1;
            ShowAmmoMessage(0, 3);
        }
    } else if (g_player.ammoType == 1 && needed > g_player.chainAmmo) {
        if (needed <= g_player.grapeAmmo)
            ShowAmmoMessage(1, 2);
        else if (needed <= g_player.roundAmmo)
            ShowAmmoMessage(1, 0);
        else {
            g_player.ammoType = -1;
            ShowAmmoMessage(0, 3);
        }
    } else if (g_player.ammoType == 2 && needed > g_player.grapeAmmo) {
        if (needed <= g_player.roundAmmo)
            ShowAmmoMessage(2, 0);
        else if (needed <= g_player.chainAmmo)
            ShowAmmoMessage(2, 1);
        else {
            g_player.ammoType = -1;
            ShowAmmoMessage(0, 3);
        }
    }
    if (g_playerBatteries[battery].reloadTicksLeft == 0 && g_player.ammoType != -1 &&
        g_playerBatteries[battery].manned != 0) {
        g_volleyBaseHits = 0;
        g_volleyRange = 0;
        g_volleyHits = 0;
        g_volleyUnk = 0;
        if (g_player.morale < 11)
            moraleFactor = 1.5;
        else if (g_player.morale < 27)
            moraleFactor = 1.3;
        else if (g_player.morale < 43)
            moraleFactor = 1.2;
        else
            moraleFactor = 0.0;
        if (g_player.crewHealth < 11)
            moraleFactor += 1.5;
        else if (g_player.crewHealth < 27)
            moraleFactor = moraleFactor + 1.3;
        else if (g_player.crewHealth < 43)
            moraleFactor += 1.2;
        if (moraleFactor == 0.0)
            moraleFactor = 1.0;
        g_playerBatteries[battery].reloadTicksLeft = g_cannonTypes[cannonType].reloadTicks * moraleFactor;
        g_volleyRange = g_cannonTypes[cannonType].rangeCells;
        for (i = 0; i < g_playerBatteries[battery].gunCount; i++) {
            g_volleyHits += RandomBelow(g_cannonTypes[cannonType].hitsMax - g_cannonTypes[cannonType].hitsMin + 1) +
                g_cannonTypes[cannonType].hitsMin;
            if (g_player.ammoType == 0)
                g_player.roundAmmo -= g_cannonTypes[cannonType].ammoPerShot;
            else if (g_player.ammoType == 1)
                g_player.chainAmmo -= g_cannonTypes[cannonType].ammoPerShot;
            else
                g_player.grapeAmmo -= g_cannonTypes[cannonType].ammoPerShot;
        }
        if (g_player.roundAmmo < 0)
            g_player.roundAmmo = 0;
        if (g_player.grapeAmmo < 0)
            g_player.grapeAmmo = 0;
        if (g_player.chainAmmo < 0)
            g_player.chainAmmo = 0;
        g_leftAngleUnk = g_playerHeading + 0x1e0;
        g_rightAngleUnk = g_playerHeading - 0x1e0;
        if (g_leftAngleUnk > 0x77f)
            g_leftAngleUnk = g_leftAngleUnk - 0x780;
        if (g_rightAngleUnk < 0)
            g_rightAngleUnk = g_rightAngleUnk + 0x780;
        if (battery < 4) {
            ship = SimulateShipEncounters(-1, g_volleyRange, g_leftAngleUnk);
            if (g_voyageViewIndex == 0)
                g_fireSpriteUnk = 0x79;
            if (g_voyageViewIndex == 2)
                g_fireSpriteUnk = 6;
        } else {
            ship = SimulateShipEncounters(-1, g_volleyRange, g_rightAngleUnk);
            if (g_voyageViewIndex == 0)
                g_fireSpriteUnk = 6;
            if (g_voyageViewIndex == 2)
                g_fireSpriteUnk = 0x79;
        }
        switch (RandomBelow(4)) {
        case 0:
            PlaySoundEffect(1);
            break;
        case 1:
            PlaySoundEffect(0x1c);
            break;
        case 2:
            PlaySoundEffect(0x1d);
            break;
        case 3:
            PlaySoundEffect(0x1e);
            break;
        }
        if (g_voyageViewIndex == 1 && battery < 4) {
            g_seaSpriteFrameUnk = 1;
            CopySurfaceRectTransparent(g_sceneImage, 0, 0x96, 0x60, 0x2c, g_drawSurface, 0x6d, 0x51);
        }
        if (g_voyageViewIndex == 3 && battery > 3 && battery < 8) {
            g_seaSpriteFrameUnk = 1;
            CopySurfaceRectTransparent(g_sceneImage, 0, 0x96, 0x60, 0x2c, g_drawSurface, 0x6d, 0x51);
        }
        ShowSurface(g_drawSurface);
        if (ship == -1) {
            for (shot = 0; shot < 4; shot++) {
                if (g_shots[shot].inUse == 0) {
                    g_shots[shot].inUse = 1;
                    g_shots[shot].spriteIndex = 0;
                    /* The original writes a dword here (0x2EA1E): delayUnk is 2 bytes of the 23-byte record. */
                    g_shots[shot].delayUnk = 10 + g_volleyRange;
                    if (battery < 4) {
                        g_shots[shot].worldRow = g_playerX << 8;
                        g_shots[shot].worldCol = g_playerY << 8;
                        g_shots[shot].worldRow += g_raySteps[g_leftAngleUnk].rowStep * (g_volleyRange << 6);
                        g_shots[shot].worldCol += g_raySteps[g_leftAngleUnk].colStep * (g_volleyRange << 6);
                        g_shots[shot].worldRow >>= 8;
                        g_shots[shot].worldCol >>= 8;
                    } else {
                        g_shots[shot].worldRow = g_playerX << 8;
                        g_shots[shot].worldCol = g_playerY << 8;
                        g_shots[shot].worldRow += g_raySteps[g_rightAngleUnk].rowStep * (g_volleyRange << 6);
                        g_shots[shot].worldCol += g_raySteps[g_rightAngleUnk].colStep * (g_volleyRange << 6);
                        g_shots[shot].worldRow >>= 8;
                        g_shots[shot].worldCol >>= 8;
                    }
                    if (HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) > 0x95 && HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) < 0x9a) {
                        g_shots[shot].inUse = 0;
                        g_shots[shot].listedUnk = 0;
                        break;
                    }
                    if (HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) > 99 && HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) < 107) {
                        if (battery < 4) {
                            while (HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) > 99 && HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) < 107) {
                                g_shots[shot].worldRow -= 2 * g_raySteps[g_leftAngleUnk].rowStep;
                                g_shots[shot].worldCol -= 2 * g_raySteps[g_leftAngleUnk].colStep;
                            }
                        } else {
                            while (HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) > 99 && HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) < 107) {
                                g_shots[shot].worldRow -= 2 * g_raySteps[g_rightAngleUnk].rowStep;
                                g_shots[shot].worldCol -= 2 * g_raySteps[g_rightAngleUnk].colStep;
                            }
                        }
                    }
                    g_shots[shot].cellValue = HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6);
                    HW_SEA_CELL(g_shots[shot].worldRow >> 6, g_shots[shot].worldCol >> 6) = shot + 0x96;
                    break;
                }
            }
        } else {
            if (g_ships[ship].useAltSpeedUnk == 0) {
                g_ships[ship].useAltSpeedUnk = 1;
                needed = GetNationRelation(g_ships[ship].nation, g_player.nation);
                if (needed == 2)
                    g_player.scoreUnk = g_player.scoreUnk + -6.0f;
                if (needed == 3)
                    g_player.scoreUnk = g_player.scoreUnk + -10.0f;
                if (needed == 1)
                    g_player.scoreUnk = g_player.scoreUnk + 1;
                if (g_player.scoreUnk < 0.0)
                    g_player.scoreUnk = 0.0;
            }
            g_ships[ship].engageTicksUnk = 750;
            dy = g_ships[ship].worldCol - g_playerY;
            dx = g_ships[ship].worldRow - g_playerX;
            dy = atan2(dy, dx);
            dy *= 57.2884;
            if (dy < 0.0)
                dy += 360.0;
            sector = (int)dy / 30;
            if (sector == 12)
                sector = 0;
            dir = g_ships[ship].heading;
            dir = dir + (10 - sector);
            if (dir > 12)
                dir -= 12;
            if (dir < 1)
                dir += 12;
            dir--;
            mapDx = (g_ships[ship].worldRow >> 6) - (g_playerX >> 6);
            sector = (g_ships[ship].worldCol >> 6) - (g_playerY >> 6);
            dy = labs(mapDx);
            dx = labs(sector);
            dy = dy * dy;
            dx = dx * dx;
            dy = dy + dx;
            dist = sqrt(dy);
            g_volleyBaseHits = g_volleyHits;
            if (g_volleyRange == 0)
                g_volleyRange = 1;
            volleyFactor = 1.0 - dist * 0.5 / g_volleyRange;
            hits = g_volleyBaseHits * volleyFactor;
            switch (g_ships[ship].shipType) {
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
            ApplyShotDamage(ship, hits, dir);
            if (hits < 41) {
                g_ships[ship].stateUnk = 1;
                g_ships[ship].stateTimer = 7;
                g_ships[ship].stateDelayUnk = dist * 2 + 10;
            } else {
                g_ships[ship].stateUnk = 2;
                g_ships[ship].stateTimer = 7;
                g_ships[ship].stateDelayUnk = dist * 2 + 10;
            }
        }
    }
}

/* FUNCTION: HST 0x0002EF4E */
void FireShipBattery(char shipIndex, char battery)
{
    char cannonType;
    char i;
    int hits;
    int stock;
    int roll;
    int dist;
    int dir;
    int sector;
    double dx;
    double dy;
    float volleyFactor;
    float typeFactor;
    float scale;
    float moraleFactor;
    int mapDx;
    int mapDy;
    int dRow;
    int dCol;

    scale = 1.0;
    cannonType = g_ships[shipIndex].batteries[battery].cannonTypeUnk;
    if (g_ships[shipIndex].ammoType == 0)
        stock = g_ships[shipIndex].roundAmmo;
    else if (g_ships[shipIndex].ammoType == 1)
        stock = g_ships[shipIndex].chainAmmo;
    else
        stock = g_ships[shipIndex].grapeAmmo;
    if (g_ships[shipIndex].batteries[battery].reloadTicksLeft > 0 ||
        g_ships[shipIndex].batteries[battery].reloadTicksLeft == -1)
        return;
    if (stock < g_cannonTypes[cannonType].ammoPerShot)
        return;
    g_volleyBaseHits = 0;
    g_volleyRange = 0;
    g_volleyHits = 0;
    g_volleyUnk = 0;
    if (g_ships[shipIndex].morale < 11)
        moraleFactor = 1.5;
    else if (g_ships[shipIndex].morale < 27)
        moraleFactor = 1.3;
    else if (g_ships[shipIndex].morale < 43)
        moraleFactor = 1.2;
    else
        moraleFactor = 1.0;
    g_ships[shipIndex].batteries[battery].reloadTicksLeft = g_cannonTypes[cannonType].reloadTicks * moraleFactor;
    g_volleyRange = g_cannonTypes[cannonType].rangeCells;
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
    mapDx = (g_ships[shipIndex].worldRow >> 6) - (g_playerX >> 6);
    mapDy = (g_ships[shipIndex].worldCol >> 6) - (g_playerY >> 6);
    dy = labs(mapDx);
    dx = labs(mapDy);
    dy = dy * dy;
    dx = dx * dx;
    dy += dx;
    dist = sqrt(dy);
    roll = RandomBelow(10);
    if (roll < 10 - 4 * (dist / g_volleyRange)) {
        dy = g_playerY - g_ships[shipIndex].worldCol;
        dx = g_playerX - g_ships[shipIndex].worldRow;
        dy = atan2(dy, dx) * 57.2884;
        if (dy < 0.0)
            dy += 360.0;
        sector = (int)dy / 30;
        if (sector == 12)
            sector = 0;
        dir = g_playerHeading / 0xa0 + 1;
        dir += 10 - sector;
        if (dir > 12)
            dir -= 12;
        if (dir < 1)
            dir += 12;
        dir--;
        g_volleyBaseHits = g_volleyHits;
        dRow = (g_ships[shipIndex].worldRow >> 6) - (g_playerX >> 6);
        dCol = (g_ships[shipIndex].worldCol >> 6) - (g_playerY >> 6);
        dy = labs(dRow);
        dx = labs(dCol);
        dy = dy * dy;
        dx = dx * dx;
        dy += dx;
        dist = sqrt(dy);
        if (g_volleyRange == 0)
            g_volleyRange = 1;
        volleyFactor = 1.0 - dist * 0.5 / g_volleyRange;
        hits = g_volleyBaseHits * volleyFactor;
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
        g_ships[shipIndex].engageTicksUnk = 750;
        /* The original passes two arguments. The callee reads EBX, which still holds 67 * shipIndex, as the attacker. */
        HW_SHORT_CALL(ApplyPlayerShotDamage, hits, dir, 67 * shipIndex);
        PlaySoundEffect(0);
        CopySurfaceRect(g_drawSurface, 0, 10, 0x140, 0x7d, g_drawSurface, 0, 0);
        ShowSurface(g_drawSurface);
    }
}
