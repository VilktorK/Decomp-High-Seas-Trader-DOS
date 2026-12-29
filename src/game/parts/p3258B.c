/* Part p3258B. */
#include <conio.h>
#include <ctype.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "disk.h"
#include "hw.h"
#include "hst.h"

#define SEA_MAP_ROWS 996
#define SEA_MAP_ROW_BYTES 450

/* Nothing in the game reads this table. */
/* GLOBAL: HST 0x0003237F */
static const char g_table3237FUnk[68] = {
     0,  0,  0,  0,  0,  0,  0,  1,  2,  3,  4,  5, 26, 29, 30, 32, 33,
    34, 35, 28, 31, 54, 55, 56, 57, 58, 59, 36, 37, 38, 39, 40, 41, 42,
    43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53,  6,  7,  8,  9, 10, 11,
    12, 13, 14, 15, 16, 17, 18, 19,  0,  0,  0,  0,  0,  0,  0,  0,  0
};

/* FUNCTION: HST 0x0003258B */
void RefuseShipSale(int portIndex)
{
    CloseAnimStream();
    LoadPortScene(portIndex);
    DrawPanel(0, 0, 0x14, 4, 1);
    DrawText("Sorry captain, I would love to sell you this", g_messageArea, g_drawSurface, 10, 10, 0, 0);
    DrawText("ship, but you lack the experience.", g_messageArea, g_drawSurface, 10, 20, 0, 0);
    PlayDigiClip("e08.raw", -1);
    WaitForDoneButton(0x88, 0x1E);
    CloseSoundStream();
}

/* FUNCTION: HST 0x00032624 */
int RandomBelow(unsigned int limit)
{
    if (limit != 0)
        return rand() % limit;
    return 0;
}

/* FUNCTION: HST 0x00032644 */
void LoadSeaMap(void)
{
    int i;
    int centreX;
    int centreY;
    int x;
    int y;

    for (i = 0; i < SEA_MAP_ROWS; i++)
        g_seaMapRows[i] = malloc(SEA_MAP_ROW_BYTES);
    g_saveFile = fopen("map.dat", "rb");
    for (i = 0; i < SEA_MAP_ROWS; i++)
        DISK_READ8(g_seaMapRows[i], SEA_MAP_ROW_BYTES, 1, g_saveFile);
    fclose(g_saveFile);

    for (i = 0; i < 30; i++) {
        centreX = g_portRecordsUnk.reveals[i].mapX;
        centreY = g_portRecordsUnk.reveals[i].mapY;
        for (y = centreY - 2; y < centreY + 2; y++) {
            for (x = centreX - 2; x < centreX + 2; x++) {
                if (x > 0 && y > 0 && x < SEA_MAP_ROWS - 1 && y < SEA_MAP_ROW_BYTES - 1
                    && HW_SEA_CELL(x, y) == 0)
                    HW_SEA_CELL(x, y) = 0x15;
            }
        }
    }
    for (i = 0; i < 30; i++) {
        centreX = g_portRecordsUnk.reveals[i + 30].mapX;
        centreY = g_portRecordsUnk.reveals[i + 30].mapY;
        for (y = centreY - 2; y < centreY + 2; y++) {
            for (x = centreX - 2; x < centreX + 2; x++) {
                if (x > 0 && y > 0 && x < SEA_MAP_ROWS - 1 && y < SEA_MAP_ROW_BYTES - 1
                    && HW_SEA_CELL(x, y) == 0)
                    HW_SEA_CELL(x, y) = 0x16;
            }
        }
    }
}

/* FUNCTION: HST 0x00032778 */
void FreeSeaMap(void)
{
    int i;

    for (i = 0; i < SEA_MAP_ROWS; i++)
        free(g_seaMapRows[i]);
}

/* FUNCTION: HST 0x0003279C */
void LoadGameGraphics(void)
{
    g_panelImageUnk = AllocSurface();
    g_telescopeImage = AllocSurface();
    g_buf3ImageUnk = AllocSurface();
    g_sceneImage = AllocSurface();
    g_seaViewImage = AllocSurface();
    g_terrainImage = AllocSurface();
    g_drawSurface = AllocSurface();
    g_quitStripBackup = malloc(0x1400);
    InstallInterruptHandlers();
    LoadLbm("buf3.lbm", g_buf3ImageUnk, 0);
    LoadLbm("calm.lbm", g_seaViewImage, 0);
    LoadLbm("terrain.lbm", g_terrainImage, 0);
    g_cannonImage = LoadPartialLbm("canonew2.lbm", 0x5A, 0);
    g_cannonSprites0Unk = CreateSpriteList(8, g_cannonImage, 0, 0x15, 0x29, 1, 0, 0);
    g_cannonSprites1Unk = CreateSpriteList(8, g_cannonImage, 0x2A, 0x15, 0x15, 1, 0, 0);
    g_cannonSprites2Unk = CreateSpriteList(8, g_cannonImage, 0x40, 0x15, 0xB, 1, 0, 0);
    g_cannonSprites = CreateSpriteList(2, g_cannonImage, 0x4C, 7, 0xB, 1, 0, 0);
    SetVideoMode13h();
    InitMouse();
    LoadPaletteFile(g_palette, "calm.pal");
    LoadPaletteFile(g_stormPalUnk, "storm.pal");
    LoadPaletteFile(g_lightningPalUnk, "flash.pal");
    SetVgaPalette(g_palette);
    g_shipSprites = CreateSpriteList(6, g_buf3ImageUnk, 0x9A, 0x10, 0x10, 1, 0, 0);
    SetupMouseShape(0, g_shipSprites);
    g_panelSprites = CreateSpriteList(0x35, g_buf3ImageUnk, 0x6A, 0x10, 0x10, 1, 0, 0);
    g_smallPanelSprites = CreateSpriteList(0x30, g_buf3ImageUnk, 0xAA, 8, 8, 1, 0, 0);
    g_textFont = CreateTrimmedFont(g_buf3ImageUnk, 0, 0xE, 0xA, 2, 2);
    g_messageArea = CreateTrimmedFont(g_buf3ImageUnk, 0x35, 0xE, 0xA, 2, 2);
    g_smallFont = CreateFont(g_buf3ImageUnk, 0xBA, 6, 6);
    g_state1SpritesUnk = CreateSpriteList(8, g_sceneImage, 0x64, 0x10, 0x10, 1, 0, 0);
    g_state2SpritesUnk = CreateSpriteList(8, g_sceneImage, 0x75, 0x20, 0x20, 1, 0, 0);
    g_viewSprites = CreateSpriteList(4, g_panelImageUnk, 0x32, 0x39, 0x39, 1, 0, 0);
    g_windSpritesUnk = CreateSpriteList(0x35, g_telescopeImage, 0, 0x34, 0x32, 1, 0, 0);
    g_headingSpritesUnk = CreateSpriteList(0x35, g_panelImageUnk, 0, 0x19, 0x19, 1, 0, 0);
    g_portSprites = CreateSpriteList(5, g_panelImageUnk, 0x6B, 4, 3, 1, 0, 0);
    g_chartSprites = CreateSpriteList(3, g_panelImageUnk, 0x6F, 0xF, 0xC, 1, 0, 0);
    g_meterSpritesUnk = CreateSpriteList(0x3E, g_telescopeImage, 0x64, 0xC, 0x10, 1, 0, 0);
    g_damageSpritesUnk = CreateSpriteList(0x10, g_telescopeImage, 0x94, 0x20, 0x10, 1, 0, 0);
    g_markerSpritesUnk = CreateSpriteSheetList(0xC, g_buf3ImageUnk, 0x72, 0x9B, 8, 5, 1, 0, 0);
}

/* FUNCTION: HST 0x00032B85 */
void ReadTextInput(char *text, int x, int y, int maxLength, char lowerRest, char altStyle)
{
    int cursor;
    char key;

    while (kbhit())
        getch();
    cursor = strlen(text);
    if (cursor < 0)
        cursor = 0;
    text[cursor] = '_';
    if (altStyle == 0)
        DrawText(text, g_textFont, g_drawSurface, x, y, 0, 0);
    else
        DrawText(text, g_messageArea, g_drawSurface, x, y, 0, 0);
    ShowSurface(g_drawSurface);
    for (;;) {
        HW_IDLE();
        key = getch();
        if (key == '\r')
            break;
        if (key == 0) {
            getch();
            continue;
        }
        if ((isalpha)(key) || (isdigit)(key) || key == ' ') {
            if (lowerRest == 1 && cursor > 0)
                key = (tolower)(key);
            text[cursor] = key;
            if (cursor < maxLength - 1) {
                cursor++;
                text[cursor] = '_';
            }
            CopySurface(g_sceneImage, g_drawSurface);
            if (altStyle == 0)
                DrawText(text, g_textFont, g_drawSurface, x, y, 0, 0);
            else
                DrawText(text, g_messageArea, g_drawSurface, x, y, 0, 0);
            ShowSurface(g_drawSurface);
        } else if (key == '\b') {
            text[cursor] = 0;
            if (cursor > 0)
                cursor--;
            text[cursor] = '_';
            CopySurface(g_sceneImage, g_drawSurface);
            if (altStyle == 0)
                DrawText(text, g_textFont, g_drawSurface, x, y, 0, 0);
            else
                DrawText(text, g_messageArea, g_drawSurface, x, y, 0, 0);
            ShowSurface(g_drawSurface);
        }
    }
    text[cursor] = 0;
    CopySurface(g_sceneImage, g_drawSurface);
    if (altStyle == 0)
        DrawText(text, g_textFont, g_drawSurface, x, y, 0, 0);
    else
        DrawText(text, g_messageArea, g_drawSurface, x, y, 0, 0);
    ShowSurface(g_drawSurface);
}

/* FUNCTION: HST 0x00032D42 */
void PlayIntro(void)
{
    char palette[768];
    char skipped;

    FadeOutPalette(0);
    LoadPaletteFile(palette, "imp.pal");
    LoadLbm("imp.lbm", g_drawSurface, 0);
    ShowSurface(g_drawSurface);
    FadeInPalette(palette, 10);
    sleep(3);
    FadeOutPalette(10);
    PlayMusic("intro4.xmi");
    skipped = PlayAnimation("intro01.fuz", 10, 0, 0, g_sceneImage, g_telescopeImage, 1);
    FadeOutPalette(10);
    if (skipped == 0) {
        LoadPaletteFile(palette, "hi_seas.pal");
        LoadLbm("hi_seas.lbm", g_drawSurface, 0);
        ShowSurface(g_drawSurface);
        FadeInPalette(palette, 10);
        sleep(3);
        FadeOutPalette(10);
        PlayAnimation("credits.fuz", 10, 0, 0, g_sceneImage, g_telescopeImage, 1);
        FadeOutPalette(10);
    }
}

/* FUNCTION: HST 0x00032E62 */
void PlaceTavernPeople(void)
{
    do {
        g_tavernPeople[0].portIndex = RandomBelow(6);
    } while (g_tavernPeople[0].portIndex == g_player.homePort);
    g_tavernPeople[1].portIndex = RandomBelow(9) + 26;
    while (g_tavernPeople[1].portIndex == 27 || g_tavernPeople[1].portIndex == g_player.homePort)
        g_tavernPeople[1].portIndex = RandomBelow(9) + 26;
    do {
        g_tavernPeople[2].portIndex = RandomBelow(6) + 54;
    } while (g_tavernPeople[2].portIndex == g_player.homePort);
    do {
        g_tavernPeople[3].portIndex = RandomBelow(10) + 36;
    } while (g_tavernPeople[3].portIndex == g_player.homePort);
    do {
        g_tavernPeople[4].portIndex = RandomBelow(8) + 46;
    } while (g_tavernPeople[4].portIndex == g_player.homePort);
    do {
        g_tavernPeople[5].portIndex = RandomBelow(14) + 6;
    } while (g_tavernPeople[5].portIndex == g_player.homePort);
    g_tavernPeople[0].variantUnk = RandomBelow(3);
    g_tavernPeople[1].variantUnk = RandomBelow(3) + 3;
    g_tavernPeople[2].variantUnk = RandomBelow(3) + 6;
    g_tavernPeople[3].variantUnk = RandomBelow(3) + 9;
    g_tavernPeople[4].variantUnk = RandomBelow(3) + 12;
    g_tavernPeople[5].variantUnk = RandomBelow(3) + 15;
    UpdateArtPrice();
    g_tavernPeople[0].kind = 4;
    g_tavernPeople[1].kind = 0;
    g_tavernPeople[2].kind = 1;
    g_tavernPeople[3].kind = 2;
    g_tavernPeople[4].kind = 3;
    g_tavernPeople[5].kind = 5;
}
