/* Part p31CCE of the area game: the text screens at the start and the end of the program, the sound card setup and the
 * main program (0x31CCE to 0x32624).
 */
#include <conio.h>
#include <ctype.h>
#include <dos.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "disk.h"
#include "hw.h"

#include "hst.h"

/* FUNCTION: HST 0x00031CCE */
void ClearTextScreen(void)
{
    char *text;
    int offset;

    text = TEXT_MEMORY;
    offset = 0;
    do {
        text[offset] = ' ';
        offset += 2;
    } while (offset < 4000);
}

/* FUNCTION: HST 0x00031CF0 */
void LoadPDelayTable(void)
{
    int i;

    g_saveFile = fopen("pdelay.txt", "rt");
    i = 0;
    do {
        fscanf(g_saveFile, "%d", &g_delayTable[i]);
        i++;
    } while (i < 25);
    fclose(g_saveFile);
}

/* FUNCTION: HST 0x00031D44 */
void Load4DelayTable(void)
{
    int i;

    g_saveFile = fopen("4delay.txt", "rt");
    i = 0;
    do {
        fscanf(g_saveFile, "%d", &g_delayTable[i]);
        i++;
    } while (i < 25);
    fclose(g_saveFile);
}

/* FUNCTION: HST 0x00031D8D */
void LoadSetupConfig(void)
{
    g_saveFile = fopen("setup.cfg", "rb");
    if (g_saveFile != NULL) {
        DISK_READ16(g_setupFlagUnk, 2, 1, g_saveFile);
    } else {
        g_setupFlagUnk[0] = 1;
        g_setupFlagUnk[1] = 1;
        g_saveFile = fopen("setup.cfg", "wb");
        DISK_WRITE16(g_setupFlagUnk, 2, 1, g_saveFile);
    }
    fclose(g_saveFile);
}

/* FUNCTION: HST 0x00031E10 */
void LoadSoundConfig(void)
{
    g_saveFile = fopen("sound.cfg", "rb");
    if (g_saveFile == NULL) {
        printf("\n\n\nPlease run 'setup' before playing HIGH SEAS TRADER!\n");
        exit(0);
    }
    DISK_READ8(&g_soundDriver, 5, 1, g_saveFile);
    HW_SOUND_CARD(&g_soundDriver);
    fclose(g_saveFile);
    memset(g_driveRootUnk, 0, 20);
    g_driveRootUnk[0] = g_routeStateUnk;
    g_driveRootUnk[1] = ':';
}

/* FUNCTION: HST 0x00031F23 */
void main(int argc, char **argv)
{
    int i;

    ClearTextScreen();
    printf("HIGH SEAS TRADER\n");
    printf("Copyright 1995 Impressions Software\n");
    printf("Version 1.0\n\n");
    LoadSoundConfig();
    g_soundReady = 0;
    g_musicOn = 0;
    g_digitalOff = 1;
    g_musicOff = 1;
    AIL_startup();

    switch (g_soundIrqIndex) {
    case 0:
        g_soundIo.irq = 2;
        break;
    case 1:
        g_soundIo.irq = 3;
        break;
    case 2:
        g_soundIo.irq = 4;
        break;
    case 3:
        g_soundIo.irq = 5;
        break;
    case 4:
        g_soundIo.irq = 7;
        break;
    case 5:
        g_soundIo.irq = 10;
        break;
    case 6:
        g_soundIo.irq = 11;
        break;
    case 7:
        g_soundIo.irq = 12;
        break;
    case 8:
        g_soundIo.irq = 15;
        break;
    }

    switch (g_soundPortIndex) {
    case 0:
        g_soundIo.port = 210;
        break;
    case 1:
        g_soundIo.port = 220;
        break;
    case 2:
        g_soundIo.port = 230;
        break;
    case 3:
        g_soundIo.port = 240;
        break;
    case 4:
        g_soundIo.port = 250;
        break;
    case 5:
        g_soundIo.port = 260;
        break;
    case 6:
        g_soundIo.port = 270;
        break;
    case 7:
        g_soundIo.port = 280;
        break;
    case 8:
        g_soundIo.port = 290;
        break;
    case 9:
        g_soundIo.port = 320;
        break;
    case 10:
        g_soundIo.port = 330;
        break;
    case 11:
        g_soundIo.port = 388;
        break;
    }

    g_soundIo.dma16 = g_soundIo.dma8 = g_soundDmaSetting;

    switch (g_soundDriver) {
    case 0:
        break;
    case 1:
        InitMusicDriver("pcspkr.mdi");
        g_musicOff = 0;
        break;
    case 2:
        InitDigitalDriver("sblaster.dig");
        InitMusicDriver("sblaster.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 3:
        InitDigitalDriver("sbpro.dig");
        InitMusicDriver("sbpro1.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 4:
        InitDigitalDriver("sbpro.dig");
        InitMusicDriver("sbpro2.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 5:
        InitDigitalDriver("sb16.dig");
        InitMusicDriver("sbpro2.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 6:
        InitDigitalDriver("sb16.dig");
        InitMusicDriver("sbawe32.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 7:
        InitMusicDriver("adlib.mdi");
        g_musicOff = 0;
        break;
    case 8:
        InitMusicDriver("adlibg.mdi");
        g_musicOff = 0;
        break;
    case 9:
        InitDigitalDriver("ultra.dig");
        InitMusicDriver("ultra.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 10:
        InitDigitalDriver("sndscape.dig");
        InitMusicDriver("sndscape.mdi");
        g_digitalOff = 0;
        g_musicOff = 0;
        break;
    case 11:
        InitMusicDriver("mt32mpu.mdi");
        g_musicOff = 0;
        break;
    case 12:
        InitDigitalDriver("proaudio.dig");
        InitMusicDriver("pas.mdi");
        g_musicOff = 0;
        g_digitalOff = 0;
        break;
    case 13:
        break;
    case 14:
        InitMusicDriver("mpu401.mdi");
        g_musicOff = 0;
        break;
    }

    if (g_musicOff != 0 && g_digitalOff != 0)
        AIL_shutdown();
    for (i = 0; i < 25; i++)
        g_delayTable[i] = 0;

    if (argc > 1) {
        if (stricmp(argv[1], "-p") == 0)
            LoadPDelayTable();
        if (stricmp(argv[1], "-4") == 0)
            Load4DelayTable();
        if (stricmp(argv[1], "-1") == 0)
            g_soundSlotCount = 1;
        if (argc > 2) {
            if (stricmp(argv[2], "-p") == 0)
                LoadPDelayTable();
            if (stricmp(argv[2], "-4") == 0)
                Load4DelayTable();
            if (stricmp(argv[2], "-1") == 0)
                g_soundSlotCount = 1;
        }
    }

    LoadGameGraphics();
    PlayIntro();
    LoadSeaMap();
    InitDistanceTables();
    LoadTrigTable();
    InitShotState();
    for (;;) {
        g_visitPortIndex = -1;
        srand(time(NULL));
        LoadPortTable();
        LoadWindChartsAndZones();
        InitShipClasses();
        InitShipClassTable();
        LoadPortCoordsAndRegionTables();
        ResetVoyageState();
        SetupStartingChart();
        PlacePortsOnSeaMap();
        InitRouteTableUnk();
        InitPairTableUnk();
        RunTitleMenu();
        ApplyCaptainNameCheat();
        RunVoyage();
        g_leaveVoyageUnk = 0;
        g_leaveVoyageRequestUnk = 0;
    }
}
