/* The entry of the standalone game: the platform, then the game's own main.
 *
 *     hst [--game FOLDER] [--settings FILE] [options of the original]
 *     hst --version
 *
 * Without --game, PlatformFindGame looks for the files of the original. --settings names the settings file of the mods.
 * --version prints the version of this project. The "Version 1.0" that the game prints when it starts is that of the original.
 * The headless build also takes --replay FILE, --out FOLDER, --state N and --sound.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "image.h"
#include "../platform.h"
#ifdef HST_HEADLESS
#include "../headless/state.h"
#endif

void RunGame(int argc, char **argv);
void HstMilesStartAudio(void);

#define ARGUMENTS 16

#ifdef HST_HEADLESS
/* The scalars of SIZE saved bytes: runs of equal width, so that the checksum is the same on hosts of both byte orders. */
static void AddState(const unsigned char *data, int size)
{
    const unsigned char *widths = HstImageWidths() + (data - g_image);
    int at = 0;

    while (at < size) {
        int width = widths[at] != 0 && at + widths[at] <= size ? widths[at] : 1, start = at;

        do
            at += width;
        while (at + width <= size && widths[at] == width);
        HeadlessAddState(data + start, width, (at - start) / width);
    }
}

/* The replays name the globals of the original: hand each one to the backend, in address order. */
static void RegisterGlobals(void)
{
    const unsigned char *saved = NULL;      /* the saved globals that stand one behind the other */
    int i, k, savedSize = 0;

    HeadlessSetImage(HST_DATA_BASE, g_image, HstImageByte, HST_DATA_SIZE);
    for (i = 0; i < g_mapGlobalCount; i++) {
        const HstMapGlobal *global = &g_mapGlobals[i];
        unsigned char *data;
        int size = global->size;

        if (global->address < HST_DATA_BASE || global->address >= HST_DATA_BASE + HST_DATA_SIZE)
            continue;
        data = g_image + (global->address - HST_DATA_BASE);
        for (k = 0; k < g_pointerGlobalCount; k++)
            if (g_pointerGlobals[k].address == global->address) {
                data = g_pointerGlobals[k].data;
                size = (int)g_pointerGlobals[k].size;       /* pointer sets index it by host pointers */
            }
        if (global->saved) {
            if (saved != NULL && saved + savedSize != data) {
                AddState(saved, savedSize);
                saved = NULL;
            }
            savedSize = (saved != NULL ? savedSize : 0) + global->size;
            saved = data + global->size - savedSize;
        }
        HeadlessAddAddress(global->address, global->name, data, size);
    }
    if (saved != NULL)
        AddState(saved, savedSize);
}
#endif

int main(int argc, char **argv)
{
    const char *folder = NULL;
    char *game[ARGUMENTS];
    int count = 0, i;

    game[count++] = argv[0];
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--game") == 0 && i + 1 < argc)
            folder = argv[++i];
        else if ((strcmp(argv[i], "--replay") == 0 || strcmp(argv[i], "--out") == 0 || strcmp(argv[i], "--state") == 0
                  || strcmp(argv[i], "--settings") == 0)
                 && i + 1 < argc)
            i++;                                /* PlatformStart reads these */
        else if (strcmp(argv[i], "--sound") == 0)
            continue;
        else if (strcmp(argv[i], "--version") == 0) {
            puts("Decomp-High-Seas-Trader-DOS " HST_VERSION);
            return 0;
        }
        else if (count < ARGUMENTS - 1)
            game[count++] = argv[i];
    }
#if defined(__i386__) || defined(__x86_64__)
    {
        /* Watcom's control word: round to nearest, 53-bit precision. */
        const unsigned short control = 0x127F;

        __asm__ volatile("fldcw %0" : : "m"(control));
    }
#endif
#ifdef HST_HEADLESS
    RegisterGlobals();
#endif
    if (!PlatformStart(argc, argv))
        return 1;
    atexit(PlatformStop);
    if (!PlatformFindGame(folder))
        return 1;
#ifdef HST_HEADLESS
    /* Before main, Watcom's runtime calibrates delay() against the DOS clock for two seconds. The replays count it. */
    PlatformWait(2000);
#else
    HstMilesStartAudio();
#endif
#ifdef HST_HEADLESS
    for (i = 0; i < HeadlessReplayOptionCount() && count < ARGUMENTS - 1; i++)
        game[count++] = (char *)HeadlessReplayOption(i);
#endif
    game[count] = NULL;
    RunGame(count, game);
    return 0;
}
