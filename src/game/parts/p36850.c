/* Part p36850 of the area game: the distance tables, the trig table, the wind and chart files, the
 * uncharted zones, the port placement on the sea map and the three panel drawers. The original is the
 * code at 0x36850 to 0x37B17.
 */
#include <stdio.h>
#include <string.h>
#include "hst.h"
#include "disk.h"

/* FUNCTION: HST 0x00036850 */
void InitDistanceTables(void)
{
    float distance;
    int i;

    distance = 0.005;
    i = 0;
    for (;;) {
        g_distanceSteps[i].textureStep = distance * 256.0f;
        g_distanceSteps[i].screenTop = 32.0f / distance;
        g_distanceSteps[i].screenTop >>= 1;
        g_distanceSteps[i].screenTop = 74 - g_distanceSteps[i].screenTop;
        g_distanceScales[i].spriteY = 64.0f / distance;
        g_distanceScales[i].spriteScaleUnk = g_distanceScales[i].spriteY;
        g_distanceScales[i].spriteY >>= 1;
        g_distanceScales[i].spriteScaleUnk >>= 1;
        g_distanceScales[i].spriteY = 68 - g_distanceScales[i].spriteY;
        g_shotDistanceScales[i].spriteY = 16.0f / distance;
        g_shotDistanceScales[i].spriteScaleUnk = g_shotDistanceScales[i].spriteY;
        g_shotDistanceScales[i].spriteY >>= 1;
        g_shotDistanceScales[i].spriteScaleUnk >>= 1;
        g_shotDistanceScales[i].spriteY = 85 - g_shotDistanceScales[i].spriteY;
        i++;
        if (i == 1152)
            break;
        distance += 0.005;
    }
}

/* FUNCTION: HST 0x00036988 */
void LoadTrigTable(void)
{
    g_saveFile = fopen("trig.dat", "rb");
    DISK_READ32(g_raySteps, 0x5A00, 1, g_saveFile);
    fclose(g_saveFile);
}

/* FUNCTION: HST 0x000369CD */
void LoadWindChartsAndZones(void)
{
    int i;
    int k;
    int chart;
    int n;      /* the character index of a chart name, then the line count of p_areas.txt: the original keeps
                   both in one register */
    int mapX;
    int mapY;
    int spriteIndex;

    g_saveFile = fopen("wind.txt", "rt");
    for (i = 0; i < 68; i++) {
        fscanf(g_saveFile, "%d %d %d", &mapX, &mapY, &spriteIndex);
        g_seaMarkers[i].mapX = mapX;
        g_seaMarkers[i].mapY = mapY;
        g_seaMarkers[i].spriteIndex = spriteIndex;
    }
    fclose(g_saveFile);
    g_saveFile = 0;

    g_saveFile = fopen("charts.txt", "rt");
    for (i = 0; i < 20; i++)
        fscanf(g_saveFile, "%s %d %d %d %d", g_charts[i].name, &g_charts[i].minX, &g_charts[i].minY,
               &g_charts[i].maxX, &g_charts[i].maxY);
    if (g_saveFile != 0) {
        fclose(g_saveFile);
        g_saveFile = 0;
    }

    /* Underscores in the chart names become spaces. */
    for (i = 0; i < 20; i++) {
        for (n = 0; n < strlen(g_charts[i].name); n++) {
            if (g_charts[i].name[n] == '_')
                g_charts[i].name[n] = ' ';
        }
    }

    for (i = 0; i < 100; i++) {
        g_chartMarkers[i].chartIndex = -1;
        g_chartMarkers[i].mapX = -1;
        g_chartMarkers[i].mapY = -1;
    }
    for (i = 0; i < 20; i++) {
        g_unchartedZones[i].chartIndex = -1;
        g_unchartedZones[i].zoneX = -1;
        g_unchartedZones[i].zoneY = -1;
    }

    /* Each zone takes a random number of lines of p_areas.txt, the last one read is kept. */
    for (i = 0; i < 20; i++) {
        n = RandomBelow(485);
        g_saveFile = fopen("p_areas.txt", "rt");
        for (k = 0; k < n; k++)
            fscanf(g_saveFile, "%d %d", &g_unchartedZones[i].zoneX, &g_unchartedZones[i].zoneY);
        fclose(g_saveFile);
        /* The last chart whose rectangle, edges included, holds the zone. */
        for (chart = 0; chart < 20; chart++) {
            if (g_charts[chart].minX - 1 < g_unchartedZones[i].zoneX
                && g_charts[chart].minY - 1 < g_unchartedZones[i].zoneY
                && g_unchartedZones[i].zoneX < g_charts[chart].maxX + 1
                && g_unchartedZones[i].zoneY < g_charts[chart].maxY + 1)
                g_unchartedZones[i].chartIndex = chart;
        }
    }
    if (g_saveFile != 0)
        fclose(g_saveFile);
}

/* FUNCTION: HST 0x00036C29 */
void RerollRandomZone(void)
{
    int count;
    int zone;
    int k;

    if (RandomBelow(4) == 0) {
        zone = RandomBelow(20);
        g_saveFile = fopen("p_areas.txt", "rt");
        count = RandomBelow(485);
        for (k = 0; k < count; k++)
            fscanf(g_saveFile, "%d %d", &g_unchartedZones[zone].zoneX, &g_unchartedZones[zone].zoneY);
        fclose(g_saveFile);
    }
}

/* Ports 0 to 29 go on random open cells (the first group of rectangles), then ports 30 to 59 (the second group).
 * A cell is rejected when it lies inside one of the rectangles, or when the sea map cell is not 0. The cells
 * around a port that are still open get 0x15 for the first group and 0x16 for the second. The flood loops
 * cover x - 1 to x and y - 1 to y only, not the 3 x 3 block.
 */
/* FUNCTION: HST 0x00036CB1 */
void PlacePortsOnSeaMap(void)
{
    int level;
    int port;
    int x;
    int k;
    int y;
    int blocked;
    int i;
    int j;

    port = 0;
    for (k = 0; k < 30; k++) {
        do {
            blocked = 0;
            x = RandomBelow(996);
            y = RandomBelow(450);
            if (x > 0xEC && y > 0xFA && x < 0x112 && y < 0x10A)
                blocked = 1;
            if (x > 0xEB && y > 0x10B && x < 0x142 && y < 0x1C2)
                blocked = 1;
            if (x > 0x1F2 && y > 0x77 && x < 0x226 && y < 0xA9)
                blocked = 1;
            if (x > 0x234 && y > 0x6E && x < 0x266 && y < 0x8B)
                blocked = 1;
            if (x > 0x1E6 && y > 0xB6 && x < 0x21F && y < 0xD7)
                blocked = 1;
            if (x > 0x21D && y > 0x9F && x < 0x245 && y < 0xC6)
                blocked = 1;
            if (x > 0x252 && y > 0xAD && x < 0x281 && y < 0xC9)
                blocked = 1;
            if (x > 0x15F && y > 0x173 && x < 0x171 && y < 0x186)
                blocked = 1;
            if (x > 0x358 && y > 0xDD && x < 0x366 && y < 0xEE)
                blocked = 1;
            if (x > 0x333 && y > 0x107 && x < 0x351 && y < 0x12D)
                blocked = 1;
            if (x > 0x139 && y > 0xA8 && x < 0x14A && y < 0xBA)
                blocked = 1;
            if (x > 0xEB && y > 0xE0 && x < 0x116 && y < 0xEC)
                blocked = 1;
            if (x > 0x121 && y > 0xE2 && x < 0x145 && y < 0x10B)
                blocked = 1;
            if (x > 0x151 && y > 0xED && x < 0x163 && y < 0x10B)
                blocked = 1;
            if (x > 0x1FD && y > 0x10C && x < 0x21F && y < 0x11F)
                blocked = 1;
            if (x > 0x286 && y > 0x13F && x < 0x297 && y < 0x152)
                blocked = 1;
            if (x > 0x224 && y > 0x7C && x < 0x236 && y < 0x8B)
                blocked = 1;
            if (HW_SEA_CELL(x, y) != 0)
                blocked = 1;
        } while (blocked != 0);
        g_portRecordsUnk.reveals[port].mapX = x;
        g_portRecordsUnk.reveals[port].mapY = y;
        if (k < 10)
            g_portRecordsUnk.reveals[port].revealLevelUnk = 1650;
        else if (k < 20)
            g_portRecordsUnk.reveals[port].revealLevelUnk = (level = RandomBelow(5) + 1651);
        else
            g_portRecordsUnk.reveals[port].revealLevelUnk = RandomBelow(100) + 1656;
        g_portRecordsUnk.reveals[port].revealed = 0;
        port++;
        for (j = y - 1; j < y + 1; j++) {
            for (i = x - 1; i < x + 1; i++) {
                if (i > 0 && j > 0 && i < 995 && j < 449) {
                    if (HW_SEA_CELL(i, j) == 0)
                        HW_SEA_CELL(i, j) = 0x15;
                }
            }
        }
    }
    RandomBelow(996);
    RandomBelow(450);
    for (k = 0; k < 30; k++) {
        do {
            blocked = 0;
            x = RandomBelow(996);
            y = RandomBelow(450);
            if (x > 0xEC && y > 0xFA && x < 0x112 && y < 0x10A)
                blocked = 1;
            if (x > 0xEB && y > 0x10B && x < 0x142 && y < 0x1C2)
                blocked = 1;
            if (x > 0x1F2 && y > 0x77 && x < 0x21C && y < 0x9B)
                blocked = 1;
            if (x > 0x234 && y > 0x6E && x < 0x266 && y < 0x8B)
                blocked = 1;
            if (x > 0x1E6 && y > 0xB6 && x < 0x21F && y < 0xD7)
                blocked = 1;
            if (x > 0x21D && y > 0x9F && x < 0x245 && y < 0xC6)
                blocked = 1;
            if (x > 0x252 && y > 0xAD && x < 0x281 && y < 0xC9)
                blocked = 1;
            if (x > 0x15F && y > 0x173 && x < 0x171 && y < 0x186)
                blocked = 1;
            if (x > 0x358 && y > 0xDD && x < 0x366 && y < 0xEE)
                blocked = 1;
            if (x > 0x333 && y > 0x107 && x < 0x351 && y < 0x12D)
                blocked = 1;
            if (x > 0x139 && y > 0xA8 && x < 0x14A && y < 0xBA)
                blocked = 1;
            if (x > 0xEB && y > 0xE0 && x < 0x116 && y < 0xEC)
                blocked = 1;
            if (x > 0x121 && y > 0xE2 && x < 0x145 && y < 0x10B)
                blocked = 1;
            if (x > 0x151 && y > 0xED && x < 0x163 && y < 0x10B)
                blocked = 1;
            if (x > 0x1FD && y > 0x10C && x < 0x21F && y < 0x11F)
                blocked = 1;
            if (x > 0x286 && y > 0x13F && x < 0x297 && y < 0x152)
                blocked = 1;
            if (HW_SEA_CELL(x, y) != 0)
                blocked = 1;
        } while (blocked != 0);
        g_portRecordsUnk.reveals[port].mapX = x;
        g_portRecordsUnk.reveals[port].mapY = y;
        if (k < 10)
            g_portRecordsUnk.reveals[port].revealLevelUnk = 1650;
        else if (k < 20)
            g_portRecordsUnk.reveals[port].revealLevelUnk = RandomBelow(5) + 1651;
        else
            g_portRecordsUnk.reveals[port].revealLevelUnk = RandomBelow(100) + 1656;
        g_portRecordsUnk.reveals[port].revealed = 0;
        port++;
        for (j = y - 1; j < y + 1; j++) {
            for (i = x - 1; i < x + 1; i++) {
                if (i > 0 && j > 0 && i < 995 && j < 449) {
                    if (HW_SEA_CELL(i, j) == 0)
                        HW_SEA_CELL(i, j) = 0x16;
                }
            }
        }
    }
}

/* The four corners, then the edges and the interior. Style 2 picks the tiles at random, other styles use the fixed
 * tiles 0x2C to 0x34. The far corner (right, bottom) is assigned inside the call, as the original does.
 */
/* FUNCTION: HST 0x00037372 */
void DrawPanel(int x, int y, char tilesWide, char tilesHigh, char style)
{
    char j;
    char i;
    int bottom;
    int right;

    if (style == 2) {
        PutSprite(0, g_panelSprites, g_drawSurface, x, y, NULL);
        PutSprite(1, g_panelSprites, g_drawSurface, right = x + ((tilesWide << 4) - 16), y, NULL);
        PutSprite(2, g_panelSprites, g_drawSurface, x, bottom = y + ((tilesHigh << 4) - 16), NULL);
        PutSprite(3, g_panelSprites, g_drawSurface, right, bottom, NULL);
        for (i = 1; i < tilesWide - 1; i++)
            PutSprite(RandomBelow(8) + 12, g_panelSprites, g_drawSurface, x + (i << 4), y, NULL);
        for (i = 1; i < tilesWide - 1; i++)
            PutSprite(RandomBelow(8) + 20, g_panelSprites, g_drawSurface, x + (i << 4),
                      y + ((tilesHigh << 4) - 16), NULL);
        for (i = 1; i < tilesHigh - 1; i++)
            PutSprite(RandomBelow(8) + 28, g_panelSprites, g_drawSurface, x, y + (i << 4), NULL);
        for (i = 1; i < tilesHigh - 1; i++)
            PutSprite(RandomBelow(8) + 36, g_panelSprites, g_drawSurface, x + ((tilesWide << 4) - 16),
                      y + (i << 4), NULL);
        for (j = 1; j < tilesHigh - 1; j++) {
            for (i = 1; i < tilesWide - 1; i++)
                PutSprite(RandomBelow(8) + 4, g_panelSprites, g_drawSurface, x + (i << 4), y + (j << 4), NULL);
        }
    } else {
        PutSprite(0x2C, g_panelSprites, g_drawSurface, x, y, NULL);
        PutSprite(0x2E, g_panelSprites, g_drawSurface, right = x + ((tilesWide << 4) - 16), y, NULL);
        PutSprite(0x32, g_panelSprites, g_drawSurface, x, bottom = y + ((tilesHigh << 4) - 16), NULL);
        PutSprite(0x34, g_panelSprites, g_drawSurface, right, bottom, NULL);
        for (i = 1; i < tilesWide - 1; i++)
            PutSprite(0x2D, g_panelSprites, g_drawSurface, x + (i << 4), y, NULL);
        for (i = 1; i < tilesWide - 1; i++)
            PutSprite(0x33, g_panelSprites, g_drawSurface, x + (i << 4), y + ((tilesHigh << 4) - 16), NULL);
        for (i = 1; i < tilesHigh - 1; i++)
            PutSprite(0x2F, g_panelSprites, g_drawSurface, x, y + (i << 4), NULL);
        for (i = 1; i < tilesHigh - 1; i++)
            PutSprite(0x31, g_panelSprites, g_drawSurface, x + ((tilesWide << 4) - 16), y + (i << 4), NULL);
        for (j = 1; j < tilesHigh - 1; j++) {
            for (i = 1; i < tilesWide - 1; i++)
                PutSprite(0x30, g_panelSprites, g_drawSurface, x + (i << 4), y + (j << 4), NULL);
        }
    }
}

/* FUNCTION: HST 0x000377E9 */
void DrawTileStripUnk(int x, int y, int tileCount)
{
    int i;
    int flip;

    flip = 0;
    CopySurfaceRect(g_buf3ImageUnk, 0xD1, 0x8A, 0x10, 0x10, g_drawSurface, x, y);
    for (i = 0; i < tileCount - 2; i++) {
        if (flip != 0)
            CopySurfaceRect(g_buf3ImageUnk, 0xE1, 0x8A, 0x10, 0x10, g_drawSurface, x + 16 + (i << 4), y);
        else
            CopySurfaceRect(g_buf3ImageUnk, 0xF1, 0x8A, 0x10, 0x10, g_drawSurface, x + 16 + (i << 4), y);
        flip = 1 - flip;
    }
    CopySurfaceRect(g_buf3ImageUnk, 0x101, 0x8A, 0x10, 0x10, g_drawSurface, (tileCount << 4) + x - 16, y);
}

/* The same layout as DrawPanel with 8-pixel tiles from g_smallPanelSprites. The sprite numbers start at spriteBase:
 * 0 for styles 0 and 1, 0x0C for style 2, 0x18 for style 3 and 0x24 for style 4.
 */
/* FUNCTION: HST 0x000378C5 */
void DrawSmallPanel(int x, int y, char tilesWide, char tilesHigh, char style)
{
    int spriteBase;
    int bottom;
    int right;
    char i;
    char j;

    spriteBase = 0;
    if (style == 3 || style == 4)
        spriteBase = 0x18;
    if (style == 2 || style == 4)
        spriteBase += 0xC;

    PutSprite(spriteBase, g_smallPanelSprites, g_drawSurface, x, y, NULL);
    PutSprite(spriteBase + 1, g_smallPanelSprites, g_drawSurface, right = x + ((tilesWide << 3) - 8), y,
              NULL);
    PutSprite(spriteBase + 2, g_smallPanelSprites, g_drawSurface, x, bottom = y + ((tilesHigh << 3) - 8),
              NULL);
    PutSprite(spriteBase + 3, g_smallPanelSprites, g_drawSurface, right, bottom, NULL);
    for (i = 1; i < tilesWide - 1; i++)
        PutSprite(spriteBase + 8, g_smallPanelSprites, g_drawSurface, x + (i << 3), y, NULL);
    for (i = 1; i < tilesWide - 1; i++)
        PutSprite(spriteBase + 9, g_smallPanelSprites, g_drawSurface, x + (i << 3),
                  y + ((tilesHigh << 3) - 8), NULL);
    for (i = 1; i < tilesHigh - 1; i++)
        PutSprite(spriteBase + 10, g_smallPanelSprites, g_drawSurface, x, y + (i << 3), NULL);
    for (i = 1; i < tilesHigh - 1; i++)
        PutSprite(spriteBase + 11, g_smallPanelSprites, g_drawSurface, x + ((tilesWide << 3) - 8),
                  y + (i << 3), NULL);
    for (j = 1; j < tilesHigh - 1; j++) {
        for (i = 1; i < tilesWide - 1; i++)
            PutSprite(RandomBelow(4) + 4 + spriteBase, g_smallPanelSprites, g_drawSurface, x + (i << 3),
                      y + (j << 3), NULL);
    }
}
