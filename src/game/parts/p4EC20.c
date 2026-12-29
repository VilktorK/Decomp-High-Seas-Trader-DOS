/* Part p4EC20 of the area game: the hostile ships of the sea. SpawnHostileShip fills the first free ship slot,
 * FireShipBroadside fires one side of a ship, CalcShipTargetHeading sets its bearing to the target cell,
 * AskInvestigateShip shows the sighting panel and waits for YES or NO, and AddDaringForShip adds to g_player.daring
 * for a ship's type. The original is the code at 0x4EC20 to 0x4FF38.
 */
#include <conio.h>
#include <i86.h>
#include <math.h>

#include "hst.h"

/* FUNCTION: HST 0x0004EC20 */
void SpawnHostileShip(void)
{
    int n;
    int attempts;
    int x;
    int y;
    int minCrew;
    int maxCrew;
    int playerCellY;
    int playerCellX;
    int candidate;
    int slotCount;
    char slot;
    char i;
    char found;

    slot = 0;
    while (1) {
        if (g_ships[slot].shipType == -1)
            break;
        slot++;
        if (slot == 3)
            return;
    }
    g_ships[slot].engagedUnk = 0;
    g_ships[slot].isPirate = 0;
    g_ships[slot].sightingPendingUnk = 1;
    g_activeShipCount++;
    if (g_inZoneUnk != 0)
        g_ships[slot].shipType = RandomBelow(3);
    else if (RandomBelow(10) < 8)
        g_ships[slot].shipType = RandomBelow(3);
    else
        g_ships[slot].shipType = RandomBelow(6);
    g_ships[slot].hullUnk = 0;
    g_ships[slot].listedUnk = 0;
    g_ships[slot].heading = 0;
    g_ships[slot].targetHeading = 0;
    g_ships[slot].headingFine = 20;
    g_ships[slot].value340Unk = 0;
    g_ships[slot].stateUnk = 0;
    g_ships[slot].stateTimer = 0;
    g_ships[slot].stateDelayUnk = 0;
    g_ships[slot].value345Unk = 1;
    g_ships[slot].value334Unk = 6;
    g_ships[slot].value335Unk = 20;
    g_ships[slot].isStationaryUnk = 0;
    g_ships[slot].targetShipUnk = -1;
    g_ships[slot].nation = RandomBelow(5);
    g_ships[slot].useAltSpeedUnk = 0;
    g_ships[slot].hullMaxUnk = g_shipClasses[g_ships[slot].shipType].capacityUnk;
    g_ships[slot].ratingUnk = 0;
    g_ships[slot].canFireUnk = 0;
    g_ships[slot].rollUnk = RandomBelow(100);
    switch (g_ships[slot].shipType) {
    case 0:
        if (RandomBelow(100) < 75)
            g_ships[slot].ratingRowUnk = RandomBelow(3);
        else
            g_ships[slot].ratingRowUnk = RandomBelow(3) + 3;
        break;
    case 1:
        if (RandomBelow(100) < 75)
            g_ships[slot].ratingRowUnk = RandomBelow(4);
        else
            g_ships[slot].ratingRowUnk = RandomBelow(2) + 4;
        break;
    case 2:
        if (RandomBelow(100) < 75)
            g_ships[slot].ratingRowUnk = RandomBelow(4) + 2;
        else
            g_ships[slot].ratingRowUnk = RandomBelow(2);
        break;
    case 3:
    case 5:
        if (RandomBelow(100) < 75)
            g_ships[slot].ratingRowUnk = RandomBelow(3) + 3;
        else
            g_ships[slot].ratingRowUnk = RandomBelow(3);
        break;
    case 4:
        if (RandomBelow(100) < 75)
            g_ships[slot].ratingRowUnk = RandomBelow(5) + 1;
        else
            g_ships[slot].ratingRowUnk = 0;
        break;
    }
    g_ships[slot].combatSlotUnk = -1;
    g_ships[slot].ammoType = 0;
    g_ships[slot].roundAmmo = 50000;
    g_ships[slot].chainAmmo = 50000;
    g_ships[slot].grapeAmmo = 50000;
    g_ships[slot].health = 100;
    g_ships[slot].morale = RandomBelow(76) + 25;
    g_ships[slot].smallArms = RandomBelow(150) + 50;
    g_ships[slot].value401Unk = 0;
    g_ships[slot].value402Unk = 0;
    g_ships[slot].gold = 0;
    g_ships[slot].crewCount = 0;
    g_ships[slot].skillUnk = RandomBelow(100) + 1;
    g_ships[slot].supplyUnk[0] = RandomBelow(50);
    g_ships[slot].supplyUnk[1] = RandomBelow(50);
    g_ships[slot].supplyUnk[2] = RandomBelow(50);
    g_ships[slot].supplyUnk[4] = RandomBelow(50);
    g_ships[slot].supplyUnk[3] = RandomBelow(50);
    g_ships[slot].supplyUnk[2] = RandomBelow(50);
    g_ships[slot].progressUnk = -1;
    g_ships[slot].combatState = -1;
    for (i = 0; i < 12; i++) {
        g_ships[slot].sectorHitUnk[i] = 0;
        g_ships[slot].sectorWearUnk[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        g_ships[slot].conditionUnk[i] = 0;
        g_ships[slot].mastDamage[i] = 0;
    }
    g_ships[slot].levelUnk = RandomBelow(5);
    minCrew = 30;
    maxCrew = g_shipClasses[g_ships[slot].shipType].crewCapacity;
    n = RandomBelow(maxCrew - minCrew + 1) + minCrew;
    g_ships[slot].sailorCount = RandomBelow(n + 1);
    n = n - g_ships[slot].sailorCount;
    if (n > 0) {
        g_ships[slot].soldierCount = RandomBelow(n + 1);
        n = n - g_ships[slot].soldierCount;
    }
    g_ships[slot].apprenticeCount = n;
    g_ships[slot].broadsideAUnk = 0;
    g_ships[slot].broadsideBUnk = 0;
    for (i = 0; i < 8; i++) {
        g_ships[slot].batteries[i].cannonTypeUnk = g_ships[slot].ratingRowUnk;
        g_ships[slot].batteries[i].reloadTicksLeft = 0;
        g_ships[slot].batteries[i].gunCount = RandomBelow(g_shipClasses[g_ships[slot].shipType].maxCannonsPerBattery) + 1;
        g_ships[slot].hullUnk += g_ships[slot].batteries[i].gunCount *
            g_cannonTypes[g_ships[slot].ratingRowUnk].classFactorUnk;
    }
    for (i = 0; i < 8; i++)
        g_ships[slot].slotUnk[i] = -1;
    slotCount = RandomBelow(6) + 3;
    for (i = 0; i < slotCount; i++) {
        do {
            found = 0;
            candidate = RandomBelow(62);
            for (y = 0; y < slotCount; y++) {
                if (g_ships[slot].slotUnk[y] == candidate)
                    found = 1;
            }
        } while (found);
        g_ships[slot].slotUnk[i] = candidate;
    }
    for (i = 0; i < 8; i++)
        g_ships[slot].slotExtraUnk[i] = -1;
    if (RandomBelow(6) == 1)
        g_ships[slot].chartIndex = RandomBelow(20);
    else
        g_ships[slot].chartIndex = -1;
    g_ships[slot].chartCost = (RandomBelow(10) + 1) * 10 + 100;
    g_ships[slot].sailSpeedUnk = g_shipClasses[g_ships[slot].shipType].sailSpeedUnk;
    g_ships[slot].altSailSpeedUnk = g_shipClasses[g_ships[slot].shipType].altSailSpeedUnk;
    g_ships[slot].value339Unk = 5;
    g_ships[slot].baseSailSpeedUnk = g_ships[slot].sailSpeedUnk;
    attempts = 0;
    playerCellX = g_playerX >> 6;
    playerCellY = g_playerY >> 6;
    for (;;) {
        y = RandomBelow(3) + 8;
        if (RandomBelow(2) != 0)
            x = playerCellX + y;
        else
            x = playerCellX - y;
        y = RandomBelow(3) + 8;
        if (RandomBelow(2) != 0)
            y = playerCellY + y;
        else
            y = playerCellY - y;
        if (HW_SEA_CELL(x, y) > 199 && HW_SEA_CELL(x, y) < 212 ||
            HW_SEA_CELL(x, y) == 0)
            break;
        attempts++;
        if (attempts == 50) {
            g_ships[slot].shipType = -1;
            g_ships[slot].useAltSpeedUnk = 0;
            g_activeShipCount--;
            return;
        }
    }
    g_ships[slot].worldRow = x << 6;
    g_ships[slot].worldCol = y << 6;
    g_ships[slot].worldRowFine = g_ships[slot].worldRow << 8;
    g_ships[slot].worldColFine = g_ships[slot].worldCol << 8;
    g_ships[slot].targetMapX = -1;
    g_ships[slot].targetMapY = -1;
    g_ships[slot].savedSeaCellUnk = HW_SEA_CELL(g_ships[slot].worldRow >> 6, g_ships[slot].worldCol >> 6);
    HW_SEA_CELL(g_ships[slot].worldRow >> 6, g_ships[slot].worldCol >> 6) = slot + 100;
    g_ships[slot].mapX = g_ships[slot].worldRow >> 6;
    g_ships[slot].mapY = g_ships[slot].worldCol >> 6;
    if (RandomBelow(100) < 10 && g_ships[slot].shipType < 3 || g_inZoneUnk > 0) {
        g_ships[slot].isPirate = 1;
        g_ships[slot].useAltSpeedUnk = 1;
        g_ships[slot].isStationaryUnk = 1;
        g_ships[slot].engageTicksUnk = 750;
        g_ships[slot].ratingRowUnk = RandomBelow(3) + 3;
    } else if (g_ships[slot].savedSeaCellUnk > 199 && g_ships[slot].savedSeaCellUnk < 212 && RandomBelow(10) == 0) {
        g_ships[slot].combatSlotUnk = RandomBelow(7);
        if (g_ships[slot].combatSlotUnk == 0) {
            x = (RandomBelow(4) + 2) * 10;
            while (x > 0) {
                for (i = 0; i < 12; i++) {
                    if (x == 0)
                        break;
                    g_ships[slot].sectorHitUnk[i]++;
                    x--;
                }
                for (i = 0; i < 12; i++) {
                    if (x == 0)
                        break;
                    g_ships[slot].sectorWearUnk[i]++;
                    x--;
                }
            }
        }
        if (g_ships[slot].combatSlotUnk == 1) {
            x = (RandomBelow(9) + 2) * 10;
            while (x > 0) {
                i = RandomBelow(x) + 1;
                g_ships[slot].conditionUnk[RandomBelow(3)] += i;
                x -= i;
            }
            if (g_ships[slot].conditionUnk[0] > 100)
                g_ships[slot].conditionUnk[0] = 100;
            if (g_ships[slot].conditionUnk[1] > 100)
                g_ships[slot].conditionUnk[1] = 100;
            if (g_ships[slot].conditionUnk[2] > 100)
                g_ships[slot].conditionUnk[2] = 100;
        }
    }
    for (i = 0; i < 4; i++)
        g_ships[slot].broadsideAUnk += g_cannonTypes[g_ships[slot].ratingRowUnk].classByte19Unk;
    for (i = 4; i < 8; i++)
        g_ships[slot].broadsideBUnk += g_cannonTypes[g_ships[slot].ratingRowUnk].classByte19Unk;
    if (g_nationHostileMonthsUnk[g_ships[slot].nation] != -1) {
        g_ships[slot].useAltSpeedUnk = 1;
        g_ships[slot].isStationaryUnk = 1;
        g_ships[slot].engageTicksUnk = 750;
    }
    if (GetNationRelation(g_ships[slot].nation, g_player.nation) == 1) {
        g_ships[slot].useAltSpeedUnk = 1;
        g_ships[slot].isStationaryUnk = 1;
        g_ships[slot].engageTicksUnk = 750;
    }
    if (slot > 2)
        QuitToDos();
    ReloadShipPicture(slot);
}

/* FUNCTION: HST 0x0004F91C */
void FireShipBroadside(int shipIndex)
{
    char i;

    if (g_ships[shipIndex].progressUnk > -1)
        return;
    if (g_ships[shipIndex].canFireUnk == 0)
        return;
    if (g_ships[shipIndex].isStationaryUnk != 1)
        return;
    if (g_ships[shipIndex].fireSideUnk == 1) {
        for (i = 4; i < 8; i++) {
            if (g_ships[shipIndex].batteries[i].reloadTicksLeft == 0) {
                FireShipBattery(shipIndex, i);
                if (g_ships[shipIndex].stateUnk != 1 && g_ships[shipIndex].stateUnk != 2) {
                    g_ships[shipIndex].stateUnk = 3;
                    g_ships[shipIndex].stateTimer = 3;
                    g_ships[shipIndex].stateDelayUnk = 1;
                }
                PlaySoundEffect(1);
            }
        }
    } else if (g_ships[shipIndex].fireSideUnk == 2) {
        for (i = 0; i < 4; i++) {
            if (g_ships[shipIndex].batteries[i].reloadTicksLeft == 0) {
                FireShipBattery(shipIndex, i);
                g_ships[shipIndex].stateUnk = 3;
                g_ships[shipIndex].stateTimer = 3;
                g_ships[shipIndex].stateDelayUnk = 1;
                PlaySoundEffect(1);
            }
        }
    }
    g_ships[shipIndex].value402Unk = 1;
}

/* FUNCTION: HST 0x0004FA79 */
int CalcShipTargetHeading(int shipIndex)
{
    int row;
    int col;
    HwFloat heading;

    row = g_ships[shipIndex].worldRow >> 6;
    col = g_ships[shipIndex].worldCol >> 6;
    heading = g_ships[shipIndex].targetMapY - col;
    heading = atan2(heading, g_ships[shipIndex].targetMapX - row) * 57.2884;
    HW_STORED(heading);
    if (heading < 0)
        heading = 360.0f + heading;
    HW_STORED(heading);
    heading *= 5.3333;
    g_ships[shipIndex].targetHeading = heading;
    return g_ships[shipIndex].targetHeading;
}

/* FUNCTION: HST 0x0004FB37 */
char AskInvestigateShip(void)
{
    DrawPanel(0, 0, 20, 4, 1);
    DrawText("Captain, I've spotted a ship on the horizon.", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("It appears to be ignoring us. Should we", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    DrawText("Investigate?", g_messageArea, g_drawSurface, 10, 30, 0, 0);
    DrawSmallPanel(0x70, 0x28, 6, 2, 3);
    DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x2e, 0, 0);
    DrawSmallPanel(0xa0, 0x28, 6, 2, 3);
    DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x2e, 0, 0);
    ShowSurface(g_drawSurface);
    PlayDigiClip("pv40.raw", g_player.nation);
    for (;;) {
        DrawMouseCursor(g_drawSurface);
        UpdateSoundStream();
        if (kbhit())
            HandleKeyPress();
        g_mouseXInt = g_mouseX;
        g_mouseYInt = g_mouseY;
        if (g_mouseLeftHeld == 0 && g_buttonHeld != 0)
            g_buttonHeld = 0;
        if (g_mouseLeftHeld != 0 && g_buttonHeld == 0) {
            if (g_mouseXInt > 0x70 && g_mouseYInt > 0x28 && g_mouseXInt < 0xa0 && g_mouseYInt < 0x38) {
                DrawSmallPanel(0x70, 0x28, 6, 2, 4);
                DrawTextInColor(0x2c, "YES", g_smallFont, g_drawSurface, 0x76, 0x2e, 0, 0);
                ShowSurface(g_drawSurface);
                delay(50);
                DrawSmallPanel(0x70, 0x28, 6, 2, 3);
                DrawText("YES", g_smallFont, g_drawSurface, 0x76, 0x2e, 0, 0);
                ShowSurface(g_drawSurface);
                CloseSoundStream();
                return 1;
            }
            if (g_mouseXInt > 0xa0 && g_mouseYInt > 0x28 && g_mouseXInt < 0xd0 && g_mouseYInt < 0x38) {
                DrawSmallPanel(0xa0, 0x28, 6, 2, 4);
                DrawTextInColor(0x2c, "NO", g_smallFont, g_drawSurface, 0xa6, 0x2e, 0, 0);
                delay(50);
                DrawSmallPanel(0xa0, 0x28, 6, 2, 3);
                DrawText("NO", g_smallFont, g_drawSurface, 0xa6, 0x2e, 0, 0);
                ShowSurface(g_drawSurface);
                CloseSoundStream();
                return 0;
            }
        }
    }
}

/* FUNCTION: HST 0x0004FE7C */
void AddDaringForShip(char shipIndex)
{
    float factor;

    factor = 1.0;
    switch (g_player.shipType) {
    case 0:
    case 1:
        factor = 3.0;
        break;
    case 2:
    case 3:
        factor = 2.0;
        break;
    }
    switch (g_ships[shipIndex].shipType) {
    case 0:
        g_player.daring += factor * 0.8;
        break;
    case 1:
        g_player.daring += factor * 1.0;
        break;
    case 2:
        g_player.daring += factor * 1.8;
        break;
    case 3:
        g_player.daring += factor * 2.0;
        break;
    case 4:
        g_player.daring += factor * 2.8;
        break;
    case 5:
        g_player.daring += factor * 3.0;
        break;
    }
}
