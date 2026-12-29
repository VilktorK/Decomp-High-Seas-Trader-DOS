/* PlatformFindGame: the folder of the player's own copy of High Seas Trader.
 *
 * It takes the first of these folders that has the game:
 *   1. the folder of --game, and then no other one;
 *   2. the folder in the file game-folder.txt, which stands beside the settings of the mods;
 *   3. the current folder, the folder of the program, and the folder game in it;
 *   4. the one that the player gives on the window (ModsAskFolder). It goes into game-folder.txt.
 */
#include <stdio.h>
#include <string.h>

#include "SDL.h"

#include "mods.h"
#include "platform.h"
#include "runtime.h"

#define PATH_SIZE 1024

static char g_problem[PATH_SIZE + 256];

/* Whether the game can open the file. */
static int HasFile(const char *name)
{
    FILE *file = RtFopen(name, "rb");

    if (file == NULL) {
        return 0;
    }
    fclose(file);
    return 1;
}

/* SETUP.EXE writes the sound card into SOUND.CFG, and it is a DOS program. A copy that never ran it gets a Sound Blaster Pro 2
 * at port 220, IRQ 7 and DMA 1, the card of this build. */
static int WriteSoundConfig(void)
{
    static const unsigned char card[5] = { 4, 1, 4, 1, 'C' };
    FILE *file = RtFopen("SOUND.CFG", "wb");
    int written;

    if (file == NULL) {
        return 0;
    }
    written = fwrite(card, sizeof card, 1, file) == 1;
    return fclose(file) == 0 && written;
}

/* Takes folder as the folder of the game. Returns NULL when the game is there, else what is wrong with it. */
static const char *TryFolder(const char *folder)
{
    /* One file of each folder: the title picture, its palette, the music and film of the start, and the music driver. */
    static const char *const files[] = { "PICS\\IMP.LBM", "PALS\\IMP.PAL", "MIDI\\INTRO4.XMI", "ANIMS\\INTRO01.FUZ",
                                         "DRIVERS\\SBPRO2.MDI" };
    size_t i;

    RtSetGameFolder(folder);
    if (!HasFile("MAP.DAT")) {
        snprintf(g_problem, sizeof g_problem, "High Seas Trader is not installed in %s: it has no MAP.DAT. If you have the disks "
                 "or the CD, install the game first, for example in DOSBox.", folder);
        return g_problem;
    }
    for (i = 0; i < sizeof files / sizeof files[0]; i++) {
        if (!HasFile(files[i])) {
            snprintf(g_problem, sizeof g_problem, "The copy in %s is not complete: %s is missing.", folder, files[i]);
            return g_problem;
        }
    }
    if (!HasFile("SOUND.CFG") && !WriteSoundConfig()) {
        snprintf(g_problem, sizeof g_problem, "The game cannot write into %s, where it keeps its saved games. Copy the folder to "
                 "your disk first.", folder);
        return g_problem;
    }
    return NULL;
}

/* As TryFolder. A file of the game's folder, which a player can drop on the window as well, becomes that folder. */
static const char *TryGiven(char *path)
{
    char above[PATH_SIZE];
    size_t length = strlen(path);

    if (TryFolder(path) == NULL) {
        return NULL;
    }
    SDL_strlcpy(above, path, sizeof above);
    while (length > 0 && above[length - 1] != '/' && above[length - 1] != '\\') {
        length--;
    }
    above[length] = '\0';
    if (length > 0 && TryFolder(above) == NULL) {
        strcpy(path, above);
        return NULL;
    }
    return TryFolder(path);
}

/* Reads the first line of the file into folder, which stays empty without one. */
static void Recall(const char *file, char *folder)
{
    char *text = SDL_LoadFile(file, NULL);

    folder[0] = '\0';
    if (text != NULL) {
        text[strcspn(text, "\r\n")] = '\0';
        SDL_strlcpy(folder, text, PATH_SIZE);
        SDL_free(text);
    }
}

static void Remember(const char *file, const char *folder)
{
    SDL_RWops *out = SDL_RWFromFile(file, "w");
    size_t length = strlen(folder);
    int written = out != NULL && SDL_RWwrite(out, folder, 1, length) == length;

    if (out == NULL || SDL_RWclose(out) != 0 || !written) {
        fprintf(stderr, "%s: not written: %s\n", file, SDL_GetError());
    }
}

/* The folder of the program, and the folder game in it. */
static int TryProgramFolder(void)
{
    char *base = SDL_GetBasePath();
    char *inside = NULL;
    int found = 0;

    if (base != NULL) {
        SDL_asprintf(&inside, "%sgame", base);
        found = TryFolder(base) == NULL || TryFolder(inside) == NULL;
    }
    SDL_free(inside);
    SDL_free(base);
    return found;
}

/* PlatformFindGame, with the file that remembers the folder. */
static int FindGame(const char *folder, const char *memory)
{
    char given[PATH_SIZE];
    const char *problem = NULL;

    if (folder != NULL) {
        problem = TryFolder(folder);
        if (problem != NULL) {
            fprintf(stderr, "%s\n", problem);
        }
        return problem == NULL;
    }
    Recall(memory, given);
    if ((given[0] != '\0' && TryFolder(given) == NULL) || TryFolder(".") == NULL || TryProgramFolder()) {
        return 1;
    }
    if (given[0] != '\0') {
        problem = TryFolder(given);
    }
    while (ModsAskFolder(problem, given, sizeof given)) {
        problem = TryGiven(given);
        if (problem == NULL) {
            Remember(memory, given);
            return 1;
        }
    }
    fprintf(stderr, "Start High Seas Trader with --game and the folder of your installed copy.\n");
    return 0;
}

char *PlatformUserPath(const char *name)
{
    char *folder = SDL_GetPrefPath("", "High Seas Trader");
    char *path = NULL;

    SDL_asprintf(&path, "%s%s", folder != NULL ? folder : "", name);
    SDL_free(folder);
    return path;
}

int PlatformFindGame(const char *folder)
{
    char *memory = PlatformUserPath("game-folder.txt");
    int found = FindGame(folder, memory);

    SDL_free(memory);
    return found;
}
