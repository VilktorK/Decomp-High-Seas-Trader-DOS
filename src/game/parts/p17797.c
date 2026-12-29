/* Part p17797 of the area game: the wind and heading test of two ships (CompareShipToPlayerUnk), the sail speeds
 * (GetPlayerSailSpeed, GetShipSailSpeed, IsShipFasterThanPlayer), the rating bonus of a ship (GetShipRatingBonusUnk),
 * the sea encounters of the ships and the player (SimulateShipEncounters), the hostile ships (UpdateHostileShips) and
 * the storm (UpdateStorm). The original is the code at 0x17797 to 0x18B5F.
 */
#include <dos.h>
#include <math.h>
#include <stdlib.h>
#include "hst.h"

/* FUNCTION: HST 0x00017797 */
char CompareShipToPlayerUnk(int shipIndex)
{
    char playerSector;
    char shipSector;
    char sectorP4;
    char sectorP5;
    char sectorM4;
    char sectorM2;
    char sectorP6;
    char playerOnWind;
    char shipOnWind;
    char sectorM3;
    float playerProj;
    float shipProj;

    playerOnWind = 0;
    shipOnWind = 0;
    sectorM4 = g_windDirection - 4;
    sectorP4 = g_windDirection + 4;
    if (sectorM4 < 0)
        sectorM4 += 12;
    if (sectorP4 > 11)
        sectorP4 -= 12;
    sectorM3 = sectorM4 + 1;
    sectorP5 = sectorP4 + 1;
    if (sectorM3 < 0)
        sectorM3 += 12;
    if (sectorP5 > 11)
        sectorP5 -= 12;
    sectorM2 = sectorM3 + 1;
    sectorP6 = sectorP5 + 1;
    if (sectorM2 < 0)
        sectorM2 += 12;
    if (sectorP6 > 11)
        sectorP6 -= 12;

    playerSector = g_playerHeading / 160 + 1;
    if (playerSector == sectorM4 || playerSector == sectorM3 || playerSector == sectorM2)
        playerOnWind = 1;
    if (playerSector == sectorP4 || playerSector == sectorP5 || playerSector == sectorP6)
        playerOnWind = 1;

    shipSector = g_ships[shipIndex].heading;
    if (shipSector == sectorM4 || shipSector == sectorM3 || shipSector == sectorM2)
        shipOnWind = 1;
    if (shipSector == sectorP4 || shipSector == sectorP5 || shipSector == sectorP6)
        shipOnWind = 1;

    if (playerOnWind == 0 && shipOnWind == 0)
        return 2;

    /* The position of each ship along the wind: row * cos + column * sin of the direction. */
    switch (g_windDirection) {
    case 0:
        shipProj = g_ships[shipIndex].worldRow * 1 + g_ships[shipIndex].worldCol * 0;
        playerProj = g_playerX * 1 + g_playerY * 0;
        break;
    case 1:
        shipProj = g_ships[shipIndex].worldRow * 0.866 + g_ships[shipIndex].worldCol * 0.5;
        playerProj = g_playerX * 0.866 + g_playerY * 0.5;
        break;
    case 2:
        shipProj = g_ships[shipIndex].worldRow * 0.5 + g_ships[shipIndex].worldCol * 0.866;
        playerProj = g_playerX * 0.5 + g_playerY * 0.866;
        break;
    case 3:
        shipProj = g_ships[shipIndex].worldRow * 0 + g_ships[shipIndex].worldCol * 1;
        playerProj = g_playerX * 0 + g_playerY * 1;
        break;
    case 4:
        shipProj = g_ships[shipIndex].worldRow * -0.5 + g_ships[shipIndex].worldCol * 0.866;
        playerProj = g_playerX * -0.5 + g_playerY * 0.866;
        break;
    case 5:
        shipProj = g_ships[shipIndex].worldRow * -0.866 + g_ships[shipIndex].worldCol * 0.5;
        playerProj = g_playerX * -0.866 + g_playerY * 0.5;
        break;
    case 6:
        shipProj = g_ships[shipIndex].worldRow * -1 + g_ships[shipIndex].worldCol * 0;
        playerProj = g_playerX * -1 + g_playerY * 0;
        break;
    case 7:
        shipProj = g_ships[shipIndex].worldRow * -0.866 + g_ships[shipIndex].worldCol * -0.5;
        playerProj = g_playerX * -0.866 + g_playerY * -0.5;
        break;
    case 8:
        shipProj = g_ships[shipIndex].worldRow * -0.5 + g_ships[shipIndex].worldCol * -0.866;
        playerProj = g_playerX * -0.5 + g_playerY * -0.866;
        break;
    case 9:
        shipProj = g_ships[shipIndex].worldRow * 0 + g_ships[shipIndex].worldCol * -1;
        playerProj = g_playerX * 0 + g_playerY * -1;
        break;
    case 10:
        shipProj = g_ships[shipIndex].worldRow * 0.5 + g_ships[shipIndex].worldCol * -0.866;
        playerProj = g_playerX * 0.5 + g_playerY * -0.866;
        break;
    case 11:
        shipProj = g_ships[shipIndex].worldRow * 0.866 + g_ships[shipIndex].worldCol * -0.5;
        playerProj = g_playerX * 0.866 + g_playerY * -0.5;
        break;
    }
    if (playerProj < shipProj)
        return 0;
    return 1;
}

/* FUNCTION: HST 0x00017B68 */
int GetPlayerSailSpeed(void)
{
    return g_playerScaledSailSpeedUnk;
}

/* FUNCTION: HST 0x00017B8A */
int GetShipSailSpeed(int shipIndex)
{
    return g_ships[shipIndex].scaledSailSpeedUnk;
}

/* FUNCTION: HST 0x00017BC1 */
char IsShipFasterThanPlayer(char shipIndex)
{
    float playerSpeed;
    HwFloat shipSpeed;
    int speed;
    double ratio;

    speed = GetShipSailSpeed(shipIndex);
    shipSpeed = speed;
    speed = GetPlayerSailSpeed();
    playerSpeed = speed;
    if (playerSpeed == 0)
        playerSpeed = 1;
    ratio = (shipSpeed = shipSpeed / playerSpeed);
    HW_STORED(shipSpeed);
    if (ratio >= 0.8 && ratio < 1.2)
        return 0;
    if (shipSpeed <= 0.8)
        return 0;
    return 1;
}

/* FUNCTION: HST 0x00017C48 */
int GetShipRatingBonusUnk(int shipIndex)
{
    int rating;
    float share;
    int total;

    if (g_ships[shipIndex].shipType >= g_player.shipType)
        rating = g_ships[shipIndex].ratingUnk - g_player.ratingUnk;
    else
        rating = g_ships[shipIndex].ratingUnk - g_player.ratingUnk + 50;
    if (rating > 80)
        rating = 80;
    if (rating < 20)
        rating = 20;
    share = rating * 0.01;
    total = g_cannonTypes[g_ships[shipIndex].ratingRowUnk].rangeCells * share;
    return total + 1;
}

/* FUNCTION: HST 0x00017D07 */
int SimulateShipEncounters(int shipIndex, int blockCount, int headingAngle)
{
    int colFine;
    int dy;
    int sector;
    int ray;
    int k;
    int radius;
    char shipRadius[4];
    int dx;
    int b;
    int shipRow[4];
    int rowFine;
    int counter;
    int shipCol[4];
    HwFloat angle;
    int rel;
    float dxFloat;

    counter = 0;
    if (shipIndex != -1) {
        rowFine = g_ships[shipIndex].worldRow << 8;
        colFine = g_ships[shipIndex].worldCol << 8;
        angle = g_playerY - g_ships[shipIndex].worldCol;
        dxFloat = g_playerX - g_ships[shipIndex].worldRow;
        angle = atan2(angle, dxFloat);
        angle *= 57.2884;
        HW_STORED(angle);
        if (angle < 0)
            angle += 360;
        HW_STORED(angle);
        sector = (int)angle / 30;
        if (sector == 12)
            sector = 0;
        k = g_playerHeading / 160 + 1;
        k += 10 - sector;
        if (k > 12)
            k -= 12;
        if (k < 1)
            k += 12;
        k--;
        if (k > 5)
            radius = g_encounterRadiusUnk[k - 6][g_player.shipType];
        else
            radius = g_encounterRadiusUnk[k][g_player.shipType];
        for (ray = 0; ray < blockCount * 64; ray++) {
            rowFine += g_raySteps[headingAngle].rowStep;
            colFine += g_raySteps[headingAngle].colStep;
            counter++;
            if (counter > 128) {
                counter = 0;
                radius++;
            }
            dx = g_playerX - (rowFine >> 8);
            dy = g_playerY - (colFine >> 8);
            if (labs(dx) <= radius && labs(dy) <= radius)
                return 1;
        }
    } else {
        rowFine = g_playerX << 8;
        colFine = g_playerY << 8;
        for (ray = 0; ray < 3; ray++) {
            if (g_ships[ray].shipType != -1) {
                angle = g_ships[ray].worldCol - g_playerY;
                dxFloat = g_ships[ray].worldRow - g_playerX;
                angle = atan2(angle, dxFloat);
                angle *= 57.2884;
                HW_STORED(angle);
                if (angle < 0)
                    angle += 360;
                HW_STORED(angle);
                sector = (int)angle / 30;
                if (sector == 12)
                    sector = 0;
                k = g_ships[ray].heading;
                k += 10 - sector;
                if (k > 12)
                    k -= 12;
                if (k < 1)
                    k += 12;
                k--;
                if (k > 5)
                    shipRadius[ray] = g_encounterRadiusUnk[k - 6][g_ships[ray].shipType];
                else
                    shipRadius[ray] = g_encounterRadiusUnk[k][g_ships[ray].shipType];
                shipRow[ray] = g_ships[ray].worldRow << 8;
                shipCol[ray] = g_ships[ray].worldCol << 8;
            }
        }
        for (ray = 0; ray < blockCount * 64; ray++) {
            rowFine += g_raySteps[headingAngle].rowStep;
            colFine += g_raySteps[headingAngle].colStep;
            counter++;
            if (counter > 128) {
                for (b = 0; b < 3; b++)
                    shipRadius[b]++;
                counter = 0;
            }
            for (b = 0; b < 3; b++) {
                if (g_ships[b].shipType != -1) {
                    dx = (shipRow[b] >> 8) - (rowFine >> 8);
                    dy = (shipCol[b] >> 8) - (colFine >> 8);
                    if (labs(dx) <= shipRadius[b] && labs(dy) <= shipRadius[b]) {
                        if (g_ships[b].engagedUnk == 0) {
                            if (g_ships[b].isPirate != 0) {
                                g_player.scoreUnk += 1;
                                g_ships[b].engagedUnk = 1;
                            } else {
                                rel = GetNationRelation(g_ships[b].nation, g_player.nation);
                                if (rel == 2)
                                    g_player.scoreUnk += -6.0f;
                                if (rel == 3)
                                    g_player.scoreUnk += -10.0f;
                                if (rel == 1)
                                    g_player.scoreUnk += 1;
                                if (g_player.scoreUnk < 0)
                                    g_player.scoreUnk = 0;
                                g_ships[b].engagedUnk = 1;
                            }
                        }
                        if (g_ships[b].isPirate == 0) {
                            if (GetNationRelation(g_player.nation, g_ships[b].nation) != 1)
                                g_nationHostileMonthsUnk[g_ships[b].nation] = 6;
                        }
                        return b;
                    }
                    if (labs(dx) <= shipRadius[b] + 2 && labs(dy) <= shipRadius[b] + 2 && g_ships[b].engagedUnk == 0) {
                        g_ships[b].engagedUnk = 1;
                        g_ships[b].useAltSpeedUnk = 1;
                        if (g_ships[b].isPirate != 0) {
                            g_player.scoreUnk += 1;
                        } else {
                            rel = GetNationRelation(g_ships[b].nation, g_player.nation);
                            if (rel == 2)
                                g_player.scoreUnk += -6.0f;
                            if (rel == 3)
                                g_player.scoreUnk += -10.0f;
                            if (rel == 1)
                                g_player.scoreUnk += 1;
                            if (g_player.scoreUnk < 0)
                                g_player.scoreUnk = 0;
                        }
                        if (g_ships[b].isPirate == 0) {
                            if (GetNationRelation(g_player.nation, g_ships[b].nation) != 1)
                                g_nationHostileMonthsUnk[g_ships[b].nation] = 6;
                        }
                    }
                }
            }
        }
    }
    return -1;
}

/* FUNCTION: HST 0x00018365 */
void UpdateHostileShips(void)
{
    int i;
    int n;

    if (g_inCombat == 0) {
        if (g_inZoneUnk == 0 && g_activeShipCount < 3 && RandomBelow(5000) == 1)
            SpawnHostileShip();
        else if (g_spawnCountdownUnk == 0 && RandomBelow(50) == 1) {
            if (g_player.rank < 2)
                n = RandomBelow(2) + 1;
            else
                n = RandomBelow(3) + 1;
            for (i = 0; i < n; i++) {
                if (g_inZoneUnk != 0 && g_activeShipCount < 3) {
                    g_spawnCountdownUnk = 0x7d0;
                    SpawnHostileShip();
                    if (g_activeShipCount == 3)
                        g_inZoneUnk = 0;
                }
            }
        }
        if (g_spawnCountdownUnk > 0)
            g_spawnCountdownUnk--;
    }
    for (i = 0; i < 3; i++) {
        if (g_ships[i].shipType != -1) {
            TickHostileShip(i);
            if (g_ships[i].stateUnk != 0) {
                if (g_ships[i].stateDelayUnk != 0) {
                    g_ships[i].stateDelayUnk--;
                    if (g_ships[i].stateUnk == 1 && g_ships[i].stateDelayUnk == 0) {
                        PlaySoundEffect(0);
                        if (g_ships[i].ratingUnk > 1)
                            ReloadShipPicture(i);
                    }
                } else {
                    g_ships[i].stateTimer--;
                    if (g_ships[i].stateTimer == 0)
                        g_ships[i].stateUnk = 0;
                }
            }
        }
        if (g_ships[i].apprenticeCount + (g_ships[i].sailorCount + g_ships[i].soldierCount) * 2 <
            g_shipClasses[g_ships[i].shipType].crewRequiredUnk >> 1 &&
            g_ships[i].shipType > -1 && g_ships[i].useAltSpeedUnk == 1) {
            DrawPanel(0, 0, 20, 3, 1);
            DrawText("They're striking their colors, captain!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            WaitForDoneButton(0x88, 0x14);
            RunPlunderScreen(i);
            g_ships[i].shipType = -1;
            g_ships[i].useAltSpeedUnk = 0;
            HW_SEA_CELL(g_ships[i].worldRow >> 6, g_ships[i].worldCol >> 6) = g_ships[i].savedSeaCellUnk;
            g_activeShipCount--;
            if (g_stormActive != 0)
                LoadPaletteFile(g_palette, "storm.pal");
            else
                LoadPaletteFile(g_palette, "calm.pal");
            UpdateSeaScreen();
            ShowSurface(g_drawSurface);
            SetVgaPalette(g_palette);
            g_seaScreenDirty = 1;
        }
    }
}

/* FUNCTION: HST 0x000185F4 */
void UpdateStorm(void)
{
    int x;
    int y;
    int dist;
    int section;
    int threshold;
    int k;
    int n;
    double dyD;
    double dxD;

    x = g_playerX >> 6;
    y = g_playerY >> 6;
    dyD = labs(g_encounter.y - y);
    dxD = labs(g_encounter.x - x);
    dyD = dyD * dyD;
    dxD = dxD * dxD;
    dyD = dyD + dxD;
    dist = sqrt(dyD);
    if (dist < 4 && g_stormActive == 0) {
        SetVgaPalette(g_lightningPalUnk);
        delay(20);
        SetVgaPalette(g_palette);
        delay(20);
        SetVgaPalette(g_lightningPalUnk);
        LoadLbm("storm.lbm", g_seaViewImage, 0);
        SetVgaPalette(g_stormPalUnk);
        delay(20);
        SetVgaPalette(g_lightningPalUnk);
        delay(20);
        SetVgaPalette(g_stormPalUnk);
        g_stormActive = 1;
    }
    if (g_stormActive != 0 && RandomBelow(100) == 1) {
        for (x = 0; x < 3; x++) {
            if (RandomBelow(2) != 0) {
                SetVgaPalette(g_lightningPalUnk);
                delay(20);
                SetVgaPalette(g_stormPalUnk);
                delay(20);
            }
        }
    }
    if (g_stormActive != 0 && g_stormTickUnk > 350) {
        g_stormTickUnk = 0;
        g_player.morale -= RandomBelow(4);
        g_player.crewHealth -= RandomBelow(3);
        if (g_player.morale < 0)
            g_player.morale = 0;
        if (g_player.crewHealth < 0)
            g_player.crewHealth = 0;
        threshold = g_player.helmsmanSkill >> 1;
        if (RandomBelow(100) > threshold + 25 && g_isSailingUnk != 0) {
            switch (RandomBelow(3)) {
            case 0:
                g_player.stormDamage[0] += RandomBelow(16);
            case 1:
                g_player.stormDamage[0] += RandomBelow(16);
                g_player.stormDamage[1] += RandomBelow(16);
            case 2:
                g_player.stormDamage[0] += RandomBelow(16);
                g_player.stormDamage[1] += RandomBelow(16);
                g_player.stormDamage[2] += RandomBelow(16);
            }
            if (g_player.stormDamage[0] > 100)
                g_player.stormDamage[0] = 100;
            if (g_player.stormDamage[1] > 100)
                g_player.stormDamage[1] = 100;
            if (g_player.stormDamage[2] > 100)
                g_player.stormDamage[2] = 100;
        }
        threshold = (g_player.helmsmanSkill >> 1) + 45 + dist * 10;
        if (RandomBelow(100) > threshold || g_lostControlFlagUnk == 1) {
            g_lostControlFlagUnk = 0;
            DrawPanel(0, 0, 20, 4, 1);
            DrawText("Captain, we've lost control of the ship!", g_messageArea, g_drawSurface, 10, 10, NULL, 0);
            DrawText("We'll be blown off course!", g_messageArea, g_drawSurface, 10, 20, NULL, 0);
            PlayDigiClip("pv46.raw", g_player.nation);
            WaitForDoneButton(0x88, 0x1e);
            CloseSoundStream();
            FadeOutPalette(5);
            x = g_playerX >> 6;
            y = g_playerY >> 6;
            for (;;) {
                k = RandomBelow(25);
                if (RandomBelow(2) != 0)
                    x += k;
                else
                    x -= k;
                k = RandomBelow(25);
                if (RandomBelow(2) != 0)
                    y += k;
                else
                    y -= k;
                if (HW_SEA_CELL(x, y) > 0xc7 && HW_SEA_CELL(x, y) < 0xd4) {
                    if (TraceSeaLine(g_playerX >> 6, g_playerY >> 6, x, y, 0) == 0)
                        break;
                }
                if (HW_SEA_CELL(x, y) != 0)
                    continue;
                if (TraceSeaLine(g_playerX >> 6, g_playerY >> 6, x, y, 0) != 0)
                    continue;
                break;
            }
            g_playerX = x << 6;
            g_playerY = y << 6;
            g_playerFineX = x << 14;
            g_playerFineY = y << 14;
            for (k = 0; k < 3; k++) {
                g_player.stormDamage[k] += RandomBelow(21);
                if (g_player.stormDamage[k] > 100)
                    g_player.stormDamage[k] = 100;
            }
            n = RandomBelow(4) + 2;
            for (k = 0; k < n; k++) {
                section = RandomBelow(12);
                g_player.upperHullDamage[section] += RandomBelow(21);
                if (g_player.upperHullDamage[section] > 100)
                    g_player.upperHullDamage[section] = 100;
            }
            n = RandomBelow(3) + 1;
            for (k = 0; k < n; k++) {
                section = RandomBelow(12);
                g_player.lowerHullDamage[section] += RandomBelow(21);
                if (g_player.lowerHullDamage[section] > 100)
                    g_player.lowerHullDamage[section] = 100;
            }
            g_stormActive = 0;
            g_encounter.active = 0;
            LoadPaletteFile(g_palette, "calm.pal");
            LoadLbm("calm.lbm", g_seaViewImage, 0);
            UpdateSeaFrame();
            FadeInPalette(g_palette, 5);
        }
    }
    g_stormTickUnk++;
}
