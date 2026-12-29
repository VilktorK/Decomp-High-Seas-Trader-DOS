/* SOURCES: src/platform/runtime/files.c */
/* LIBS: sdl2 */
/* The search for the game's folder: the places in their order, what is wrong with a folder, SOUND.CFG, and the folder that is
 * remembered. The test includes find_game.c and answers for the window. The folders are made in the output folder.
 */
#define _DEFAULT_SOURCE
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define HST_MODS
#include "../../src/platform/sdl/find_game.c"

static const char *const g_gameFiles[] = { "MAP.DAT", "PICS/IMP.LBM", "PALS/IMP.PAL", "MIDI/INTRO4.XMI", "ANIMS/INTRO01.FUZ",
                                           "DRIVERS/SBPRO2.MDI" };
#define GAME_FILES ((int)(sizeof g_gameFiles / sizeof g_gameFiles[0]))

static int g_failures;
static char g_out[1024];
static char g_memory[1100];

/* The answers of the player, and what the window was asked with. */
static const char *g_answers[4];
static int g_answerCount;
static int g_asked;
static char g_problems[4][1300];
static char g_first[1024];

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

int ModsAskFolder(const char *problem, char *folder, int size)
{
    if (g_asked == 0)
        snprintf(g_first, sizeof g_first, "%s", folder);
    snprintf(g_problems[g_asked], sizeof g_problems[0], "%s", problem != NULL ? problem : "");
    if (g_asked == g_answerCount)
        return 0;
    snprintf(folder, (size_t)size, "%s", g_answers[g_asked++]);
    return 1;
}

static const char *Path(const char *name)
{
    static char paths[4][2048];
    static int next;

    next = (next + 1) % 4;
    snprintf(paths[next], sizeof paths[0], "%s/%s", g_out, name);
    return paths[next];
}

static void WriteFile(const char *path, const char *text)
{
    FILE *file = fopen(path, "wb");

    fputs(text, file);
    fclose(file);
}

/* A game with all the files that are checked but one, or -1 for all. */
static void MakeGame(const char *name, int without)
{
    static const char *const folders[] = { "", "PICS", "PALS", "MIDI", "ANIMS", "DRIVERS" };
    char path[4096];
    int i;

    for (i = 0; i < 6; i++) {
        snprintf(path, sizeof path, "%s/%s", Path(name), folders[i]);
        mkdir(path, 0755);
    }
    for (i = 0; i < GAME_FILES; i++) {
        snprintf(path, sizeof path, "%s/%s", Path(name), g_gameFiles[i]);
        if (i != without)
            WriteFile(path, "x");
        else
            remove(path);
    }
    snprintf(path, sizeof path, "%s/SOUND.CFG", Path(name));
    remove(path);
}

static void RemoveGame(const char *name)
{
    char path[4096];

    snprintf(path, sizeof path, "%s/MAP.DAT", Path(name));
    CHECK(remove(path) == 0);
}

/* Whether the game reads its files from this folder: each has a file of its own for this. */
static int Reads(const char *name)
{
    char path[4096];
    FILE *file;

    snprintf(path, sizeof path, "%s/MARK", Path(name));
    WriteFile(path, "x");
    file = RtFopen("MARK", "rb");
    if (file != NULL)
        fclose(file);
    remove(path);
    return file != NULL;
}

/* The search with these answers of the player. */
static int Find(const char *folder, const char *first, const char *second)
{
    g_answers[0] = first;
    g_answers[1] = second;
    g_answerCount = (first != NULL) + (second != NULL);
    g_asked = 0;
    memset(g_problems, 0, sizeof g_problems);
    return FindGame(folder, g_memory);
}

static int Remembered(const char *path)
{
    char *text = SDL_LoadFile(g_memory, NULL);
    int same = path == NULL ? text == NULL : text != NULL && strcmp(text, path) == 0;

    SDL_free(text);
    return same;
}

static void CheckPlaces(void)
{
    /* The program is in the output folder. */
    MakeGame("option", -1);
    MakeGame("memory", -1);
    MakeGame("current", -1);
    MakeGame("game", -1);
    MakeGame("answer", -1);
    MakeGame("", -1);
    CHECK(chdir(Path("current")) == 0);
    WriteFile(g_memory, Path("memory"));

    CHECK(Find(Path("option"), NULL, NULL) && Reads("option") && g_asked == 0);
    CHECK(Find(NULL, NULL, NULL) && Reads("memory"));
    WriteFile(g_memory, "");
    CHECK(Find(NULL, NULL, NULL) && Reads("current"));
    RemoveGame("current");
    remove(g_memory);
    CHECK(Find(NULL, NULL, NULL) && Reads(""));
    RemoveGame("");
    CHECK(Find(NULL, NULL, NULL) && Reads("game"));
    CHECK(Remembered(NULL)); /* what the search finds is not remembered */
    RemoveGame("game");

    /* The player closes the window, then answers, and the next start does not ask. */
    CHECK(!Find(NULL, NULL, NULL) && g_first[0] == '\0' && g_problems[0][0] == '\0');
    CHECK(Remembered(NULL));
    CHECK(Find(NULL, Path("answer"), NULL) && g_asked == 1 && Reads("answer") && Remembered(Path("answer")));
    CHECK(Find(NULL, NULL, NULL) && Reads("answer"));

    /* The folder is gone: the game asks again, and says what happened to the old one. */
    RemoveGame("answer");
    CHECK(!Find(NULL, NULL, NULL) && strcmp(g_first, Path("answer")) == 0 && strstr(g_problems[0], "it has no MAP.DAT") != NULL);
    CHECK(Remembered(Path("answer")));

    /* A wrong answer, and then a file of the folder. The folder of --game never asks. */
    CHECK(Find(NULL, Path("current"), Path("option/MAP.DAT")) && g_asked == 2 && Reads("option"));
    CHECK(strstr(g_problems[1], Path("current")) != NULL && Remembered(Path("option/")));
    CHECK(!Find(Path("current"), Path("option"), NULL) && g_asked == 0);
}

static void CheckMessages(void)
{
    int i;

    for (i = 0; i < GAME_FILES; i++) {
        char name[32];
        const char *problem;

        MakeGame("part", i);
        problem = TryFolder(Path("part"));
        snprintf(name, sizeof name, "%s", strrchr(g_gameFiles[i], '/') != NULL ? strrchr(g_gameFiles[i], '/') + 1 : g_gameFiles[i]);
        CHECK(problem != NULL && strstr(problem, name) != NULL && strstr(problem, Path("part")) != NULL);
        CHECK(problem != NULL && (strstr(problem, "not complete") != NULL) == (i > 0));
    }
    CHECK(TryFolder(Path("nowhere")) != NULL);
}

static void CheckSoundConfig(void)
{
    static const char card[] = { 4, 1, 4, 1, 'C' };
    size_t size = 0;
    char *text;

    MakeGame("sound", -1);
    CHECK(TryFolder(Path("sound")) == NULL);
    text = SDL_LoadFile(Path("sound/SOUND.CFG"), &size);
    CHECK(text != NULL && size == sizeof card && memcmp(text, card, sizeof card) == 0);
    SDL_free(text);
    /* One that is there stays, in any case of its name. */
    remove(Path("sound/SOUND.CFG"));
    WriteFile(Path("sound/sound.cfg"), "other");
    CHECK(TryFolder(Path("sound")) == NULL && access(Path("sound/SOUND.CFG"), F_OK) != 0);
    text = SDL_LoadFile(Path("sound/sound.cfg"), &size);
    CHECK(text != NULL && strcmp(text, "other") == 0);
    SDL_free(text);
    remove(Path("sound/sound.cfg"));
    /* A folder that nobody can write into, such as a CD. */
    CHECK(chmod(Path("sound"), 0555) == 0);
    if (access(Path("sound"), W_OK) != 0) {
        const char *problem = TryFolder(Path("sound"));

        CHECK(problem != NULL && strstr(problem, "cannot write") != NULL);
    }
    CHECK(chmod(Path("sound"), 0755) == 0);
}

int main(int argc, char **argv)
{
    (void)argc;
    snprintf(g_out, sizeof g_out, "%s", argv[1]);
    snprintf(g_memory, sizeof g_memory, "%s/game-folder.txt", g_out);
    remove(g_memory);
    CheckPlaces();
    CheckMessages();
    CheckSoundConfig();
    return g_failures != 0;
}
