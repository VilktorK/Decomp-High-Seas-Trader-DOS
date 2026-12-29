#include "hst.h"

/* A hit adds RandomBelow(26) + 20 to a sector entry of the ship, a wear adds RandomBelow(11) + 5. Both are scaled
 * by the class factor and the level factor. Each of the 12 cases of the sector switch takes three sector entries,
 * starting at (sector + 8) % 12. */
#define SECTOR_HIT(k) \
    g_ships[shipIndex].sectorHitUnk[k] += (RandomBelow(26) + 20) * classFactor * levelFactor
#define SECTOR_WEAR(k) \
    g_ships[shipIndex].sectorWearUnk[k] += (RandomBelow(11) + 5) * classFactor * levelFactor

/* FUNCTION: HST 0x000163AF */
void ResolveShipEncounterUnk(int shipIndex, char resolve)
{
    char sector;
    char other;
    float playerClassFactor;
    float classFactor;
    float levelFactor;
    int delta;
    char i;

    PlaySoundEffect(0x21);
    if (resolve != 0) {
        sector = g_ships[shipIndex].heading;
        other = g_playerHeading / 160 + 1;
    } else {
        sector = g_playerHeading / 160 + 1;
        other = g_ships[shipIndex].heading;
    }
    sector += 10 - other;
    if (sector > 12) {
        sector = sector - 12;
    }
    if (sector < 1) {
        sector = sector + 12;
    }
    sector--;

    /* Nothing reads playerClassFactor. The original keeps only the jump table of this switch, so its bytes prove that
     * each case has a statement without effect, but not which one: the values are those of the other ship below. */
    switch (g_player.shipType) {
    case 0:
        playerClassFactor = 1.0;
        break;
    case 1:
        playerClassFactor = 1.0;
        break;
    case 2:
        playerClassFactor = 0.75;
        break;
    case 3:
        playerClassFactor = 0.75;
        break;
    case 4:
        playerClassFactor = 0.5;
        break;
    case 5:
        playerClassFactor = 0.5;
        break;
    }

    /* An empty slot (type 0xFF) leaves classFactor unset. Its code can still be in the sea map after a load, and the original
     * then reads the slot where CalcPlayerMoveDelay left the sail condition factor (0x1549F). */
    HW_LEFT(classFactor, g_playerConditionFactorUnk);
    switch (g_ships[shipIndex].shipType) {
    case 0:
        classFactor = 1.0;
        break;
    case 1:
        classFactor = 1.0;
        break;
    case 2:
        classFactor = 0.75;
        break;
    case 3:
        classFactor = 0.75;
        break;
    case 4:
        classFactor = 0.5;
        break;
    case 5:
        classFactor = 0.5;
        break;
    }

    /* The level is 0 to 4. */
    switch (g_ships[shipIndex].levelUnk) {
    case 0:
        levelFactor = 1.25;
        break;
    case 1:
        levelFactor = 1.0;
        break;
    case 2:
        levelFactor = 0.9;
        break;
    case 3:
        levelFactor = 0.8;
        break;
    case 4:
        levelFactor = 0.75;
        break;
    }

    if (resolve != 0) {
        g_ships[shipIndex].useAltSpeedUnk = 1;

        g_player.upperHullDamage[0] += GetLevelFactorUnk(0, 1) * (float)((RandomBelow(26) + 20) * classFactor);
        g_player.upperHullDamage[1] += GetLevelFactorUnk(1, 1) * (float)((RandomBelow(26) + 20) * classFactor);
        g_player.upperHullDamage[11] += GetLevelFactorUnk(11, 1) * (float)((RandomBelow(26) + 20) * classFactor);
        if (g_player.upperHullDamage[11] > 100) {
            g_player.upperHullDamage[11] = 100;
        }
        if (g_player.upperHullDamage[0] > 100) {
            g_player.upperHullDamage[0] = 100;
        }
        if (g_player.upperHullDamage[1] > 100) {
            g_player.upperHullDamage[1] = 100;
        }

        g_player.lowerHullDamage[0] += GetLevelFactorUnk(0, 0) * (float)((RandomBelow(11) + 5) * classFactor);
        g_player.lowerHullDamage[1] += GetLevelFactorUnk(1, 0) * (float)((RandomBelow(11) + 5) * classFactor);
        g_player.lowerHullDamage[11] += GetLevelFactorUnk(11, 0) * (float)((RandomBelow(11) + 5) * classFactor);
        if (g_player.lowerHullDamage[11] > 100) {
            g_player.lowerHullDamage[11] = 100;
        }
        if (g_player.lowerHullDamage[0] > 100) {
            g_player.lowerHullDamage[0] = 100;
        }
        if (g_player.lowerHullDamage[1] > 100) {
            g_player.lowerHullDamage[1] = 100;
        }

        switch (sector) {
        case 0:
            SECTOR_HIT(8); SECTOR_WEAR(8); SECTOR_HIT(9); SECTOR_WEAR(9); SECTOR_HIT(10); SECTOR_WEAR(10);
            break;
        case 1:
            SECTOR_HIT(9); SECTOR_WEAR(9); SECTOR_HIT(10); SECTOR_WEAR(10); SECTOR_HIT(11); SECTOR_WEAR(11);
            break;
        case 2:
            SECTOR_HIT(10); SECTOR_WEAR(10); SECTOR_HIT(11); SECTOR_WEAR(11); SECTOR_HIT(0); SECTOR_WEAR(0);
            break;
        case 3:
            SECTOR_HIT(11); SECTOR_WEAR(11); SECTOR_HIT(0); SECTOR_WEAR(0); SECTOR_HIT(1); SECTOR_WEAR(1);
            break;
        case 4:
            SECTOR_HIT(0); SECTOR_WEAR(0); SECTOR_HIT(1); SECTOR_WEAR(1); SECTOR_HIT(2); SECTOR_WEAR(2);
            break;
        case 5:
            SECTOR_HIT(1); SECTOR_WEAR(1); SECTOR_HIT(2); SECTOR_WEAR(2); SECTOR_HIT(3); SECTOR_WEAR(3);
            break;
        case 6:
            SECTOR_HIT(2); SECTOR_WEAR(2); SECTOR_HIT(3); SECTOR_WEAR(3); SECTOR_HIT(4); SECTOR_WEAR(4);
            break;
        case 7:
            SECTOR_HIT(3); SECTOR_WEAR(3); SECTOR_HIT(4); SECTOR_WEAR(4); SECTOR_HIT(5); SECTOR_WEAR(5);
            break;
        case 8:
            SECTOR_HIT(4); SECTOR_WEAR(4); SECTOR_HIT(5); SECTOR_WEAR(5); SECTOR_HIT(6); SECTOR_WEAR(6);
            break;
        case 9:
            SECTOR_HIT(5); SECTOR_WEAR(5); SECTOR_HIT(6); SECTOR_WEAR(6); SECTOR_HIT(7); SECTOR_WEAR(7);
            break;
        case 10:
            SECTOR_HIT(6); SECTOR_WEAR(6); SECTOR_HIT(7); SECTOR_WEAR(7); SECTOR_HIT(8); SECTOR_WEAR(8);
            break;
        case 11:
            SECTOR_HIT(7); SECTOR_WEAR(7); SECTOR_HIT(8); SECTOR_WEAR(8); SECTOR_HIT(9); SECTOR_WEAR(9);
            break;
        }

        for (i = 0; i < 12; i++) {
            if (g_ships[shipIndex].sectorHitUnk[i] > 100) {
                g_ships[shipIndex].sectorHitUnk[i] = 100;
            }
            if (g_ships[shipIndex].sectorWearUnk[i] > 100) {
                g_ships[shipIndex].sectorWearUnk[i] = 100;
            }
        }

        g_isSailingUnk = 0;
        if (RandomBelow(100) < 50) {
            delta = RandomBelow(240) + 80;
            g_playerHeading += delta;
            g_viewHeading += delta;
            if (g_playerHeading > 0x77f) {
                g_playerHeading -= 0x780;
            }
            if (g_viewHeading > 0x77f) {
                g_viewHeading -= 0x780;
            }
        } else {
            delta = RandomBelow(240) + 80;
            g_playerHeading -= delta;
            g_viewHeading -= delta;
            if (g_playerHeading < 0) {
                g_playerHeading += 0x780;
            }
            if (g_viewHeading < 0) {
                g_viewHeading += 0x780;
            }
        }

        if (RandomBelow(100) < 50) {
            delta = RandomBelow(121) + 120;
            g_ships[shipIndex].headingFine += delta;
            if (g_ships[shipIndex].headingFine > 0x77f) {
                g_ships[shipIndex].headingFine -= 0x780;
            }
        } else {
            delta = RandomBelow(121) + 120;
            g_ships[shipIndex].headingFine -= delta;
            if (g_ships[shipIndex].headingFine < 0) {
                g_ships[shipIndex].headingFine += 0x780;
            }
        }
        g_ships[shipIndex].targetHeading = g_ships[shipIndex].headingFine;

        CopySurfaceRect(g_drawSurface, 0, 10, 320, 125, g_drawSurface, 0, 0);
        ShowSurface(g_drawSurface);
    }
}
