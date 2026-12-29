/* SOURCES: src/platform/headless/backend.c src/platform/runtime/files.c */

/* Runs the headless backend on the operations that headless.py wrote, and compares its events, its results and its
 * pictures.txt with the oracle's, which headless.py took from tools/oracle/machine.py in Unicorn. Also checks the set,
 * file and option lines of the replay, the file names, and the watchdog, which runs in a child process. Run as:
 *     headless <vector folder> <original folder>
 */
#if defined(__unix__) || defined(__APPLE__)
#define _POSIX_C_SOURCE 200809L
#define TEST_WATCHDOG 1
#endif

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef TEST_WATCHDOG
#include <sys/wait.h>
#endif

#include "platform/headless/state.h"
#include "platform/hw.h"
#include "platform/platform.h"
#include "platform/port/miles_port.h"
#include "platform/runtime.h"
#include "platform/vga.h"
#include "sound/fm/fm_driver.h"

/* ---- the stubs of vga.c and of the runtime: the picture, the palette, the seed and the input events */

unsigned char g_vgaMemory[64000];
unsigned char g_lowMemory[HW_LOW_LIMIT];
static unsigned char g_palette[768];
static unsigned g_seed = 1;
static FILE *g_actual;

const unsigned char *VgaPalette(void)
{
    return g_palette;
}

void VgaTimerTick(void)
{
}

void VgaInputEvent(const PlatformEvent *event)
{
    fprintf(g_actual, "event %" PRIu64 " %d %d %d %d %d\n", HeadlessMicroseconds(), event->kind, event->x, event->y,
            event->buttons, event->key);
}

void RtSrand(unsigned seed)
{
    g_seed = seed;
}

unsigned RtSeed(void)
{
    return g_seed;
}

/* ---- the stubs of miles_timer.c and miles_driver.c: no sound, as in a replay without --sound */

unsigned int HstSoundNext(void)
{
    return HST_SOUND_NEVER;
}

void HstSoundRun(unsigned int microseconds)
{
    (void)microseconds;
}

int HstMilesTimerHooked(void)
{
    return 0;
}

int HstMilesInterruptsOff(void)
{
    return 0;
}

void FmSetWriteObserver(FmWriteObserver observer, void *context)
{
    (void)context;
}

/* ---- the globals: the checksum's three blocks, in address order, and the two that the set lines write */

static int16_t g_shorts[3];
static int32_t g_ints[2];
static signed char g_chars[5];
static char g_flag;             /* registered at 0x1F00, the address of the replay's set line */
static int g_count;             /* named g_count, registered at 0x1F10 */

/* ---- checks */

static int g_checks;
static int g_failures;

static void Expect(int ok, int line, const char *what)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        if (g_failures <= 20)
            fprintf(stderr, "headless.c:%d: %s\n", line, what);
    }
}

static int JoinPath(char *out, size_t size, const char *folder, const char *name)
{
    return snprintf(out, size, "%s/%s", folder, name) < (int)size;
}

/* The memory of the operations: the same formulas as headless.py. */

static void FillScreen(unsigned k)
{
    unsigned i;

    for (i = 0; i < 64000; i++)
        g_vgaMemory[i] = (unsigned char)((i * (k + 3) + (i >> 8) * k) & 0xFF);
}

static void FillPalette(unsigned k)
{
    unsigned i;

    for (i = 0; i < 768; i++)
        g_palette[i] = (unsigned char)((i * (k + 1)) & 0x3F);
}

static void FillState(unsigned k)
{
    int j;

    for (j = 0; j < 3; j++)
        g_shorts[j] = (int16_t)((int)k * 100 + j * 7 - 50);
    for (j = 0; j < 2; j++)
        g_ints[j] = (int32_t)((int)k * 100000 + j * 12345 - 7);
    for (j = 0; j < 5; j++)
        g_chars[j] = (signed char)((int)k * 3 + j * 11 - 20);
}

/* The operations of ops.txt, in order. Each one writes what headless.py writes for it. */
static void RunOps(const char *path)
{
    char line[256], word[32];
    unsigned arg;
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        perror(path);
        Expect(0, __LINE__, "the operations file is missing");
        return;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        int count;

        arg = 0;
        count = sscanf(line, "%31s %u", word, &arg);
        if (count < 1)
            continue;
        if (strcmp(word, "seed") == 0) {
            RtSrand(arg);
        } else if (strcmp(word, "screen") == 0) {
            FillScreen(arg);
        } else if (strcmp(word, "palette") == 0) {
            FillPalette(arg);
        } else if (strcmp(word, "state") == 0) {
            FillState(arg);
        } else if (strcmp(word, "poll") == 0 || strcmp(word, "mouse") == 0) {
            unsigned i;

            for (i = 0; i < arg; i++) {
                PlatformPoll();
                fprintf(g_actual, "%s %" PRIu64 "\n", word, HeadlessMicroseconds());
            }
        } else if (strcmp(word, "retrace") == 0) {
            unsigned i;

            for (i = 0; i < arg; i++) {
                int bit = PlatformRetrace();

                fprintf(g_actual, "retrace %" PRIu64 " %d\n", HeadlessMicroseconds(), bit ? 1 : 0);
            }
        } else if (strcmp(word, "wait") == 0) {
            PlatformWait(arg);
            fprintf(g_actual, "wait %" PRIu64 "\n", HeadlessMicroseconds());
        } else if (strcmp(word, "clock") == 0) {
            unsigned ms;

            PlatformPoll();
            ms = PlatformMilliseconds();
            fprintf(g_actual, "clock %" PRIu64 " %u\n", HeadlessMicroseconds(), ms);
        } else {
            Expect(0, __LINE__, "an unknown operation in ops.txt");
        }
    }
    fclose(file);
}

/* Two files line by line: the same lines, and the same number of them. */
static void CompareFiles(const char *expectedPath, const char *actualPath, const char *what)
{
    FILE *expected = fopen(expectedPath, "r");
    FILE *actual = fopen(actualPath, "r");
    char a[512], b[512];
    int number = 0, same = 1;

    if (expected == NULL || actual == NULL) {
        same = 0;
        fprintf(stderr, "headless.c: a file to compare is missing: %s\n", what);
    } else {
        for (;;) {
            char *ra = fgets(a, sizeof a, expected);
            char *rb = fgets(b, sizeof b, actual);

            number++;
            if (ra == NULL && rb == NULL)
                break;
            if (ra == NULL || rb == NULL || strcmp(a, b) != 0) {
                same = 0;
                fprintf(stderr, "headless.c: %s, line %d\n  oracle: %s  backend: %s", what, number,
                        ra != NULL ? a : "(no line)\n", rb != NULL ? b : "(no line)\n");
                break;
            }
        }
    }
    Expect(same, __LINE__, what);
    if (expected != NULL)
        fclose(expected);
    if (actual != NULL)
        fclose(actual);
}

/* The replay's file, option and set lines, through the functions of state.h. */
static void CheckReplayLines(const char *folder)
{
    char expected[1024];
    const char *found;

    snprintf(expected, sizeof expected, "%s/scene.sav", folder);
    found = HeadlessReplayFile("save.sav");
    Expect(found != NULL && strcmp(found, expected) == 0, __LINE__, "the file line does not give folder/scene.sav");
    found = HeadlessReplayFile("C:\\SAVE.sav");
    Expect(found != NULL && strcmp(found, expected) == 0, __LINE__, "a DOS name with a drive is not normalised");
    found = HeadlessReplayFile("./Save.SAV");
    Expect(found != NULL && strcmp(found, expected) == 0, __LINE__, "a DOS name with a '.' part is not normalised");
    Expect(HeadlessReplayFile("OTHER.SAV") == NULL, __LINE__, "a file that no line gives was found");
    Expect(HeadlessReplayOptionCount() == 1, __LINE__, "the option count is not 1");
    Expect(HeadlessReplayOption(0) != NULL && strcmp(HeadlessReplayOption(0), "-p") == 0, __LINE__,
           "the option is not -p");
    Expect(HeadlessReplayOption(1) == NULL, __LINE__, "there is a second option");
}

#ifdef TEST_WATCHDOG
/* The child: a loop that never calls the platform. The watchdog must stop it with status 2. After 20 s
 * of processor time the child stops itself with status 3, so that the parent does not wait forever.
 */
static int RunStuck(void)
{
    char *args[] = {"headless", NULL};
    volatile unsigned spins = 0;

    if (!PlatformStart(1, args))
        return 1;
    while (clock() < 20 * CLOCKS_PER_SEC)
        spins++;
    fprintf(stderr, "headless: the watchdog did not stop the loop\n");
    return 3;
}

static void CheckWatchdog(const char *program, const char *folder, const char *original)
{
    char command[4096];
    int status;

    if (snprintf(command, sizeof command, "\"%s\" \"%s\" \"%s\" stuck", program, folder, original) >=
        (int)sizeof command) {
        Expect(0, __LINE__, "the command of the watchdog child is too long");
        return;
    }
    status = system(command);
    Expect(status != -1 && WIFEXITED(status) && WEXITSTATUS(status) == 2, __LINE__,
           "the watchdog did not stop a loop that does not move the clock with status 2");
}
#else
static int RunStuck(void)
{
    return 0;
}
#endif

int main(int argc, char **argv)
{
    char replayPath[1024], opsPath[1024], expectedPath[1024], expectedPicturesPath[1024], actualPath[1024];
    char picturesPath[1024];
    char *startArgs[5];
    const char *folder;

    if (argc >= 4 && strcmp(argv[3], "stuck") == 0)
        return RunStuck();
    if (argc < 3) {
        fprintf(stderr, "usage: headless <vector folder> <original folder>\n");
        return 2;
    }
    folder = argv[1];
    if (!JoinPath(replayPath, sizeof replayPath, folder, "replay.txt") ||
        !JoinPath(opsPath, sizeof opsPath, folder, "ops.txt") ||
        !JoinPath(expectedPath, sizeof expectedPath, folder, "expected.txt") ||
        !JoinPath(expectedPicturesPath, sizeof expectedPicturesPath, folder, "expected_pictures.txt") ||
        !JoinPath(actualPath, sizeof actualPath, folder, "actual.txt") ||
        !JoinPath(picturesPath, sizeof picturesPath, folder, "pictures.txt")) {
        fprintf(stderr, "headless: the vector folder name is too long\n");
        return 2;
    }

    HeadlessAddState(g_shorts, (int)sizeof g_shorts[0], 3);
    HeadlessAddState(g_ints, (int)sizeof g_ints[0], 2);
    HeadlessAddState(g_chars, (int)sizeof g_chars[0], 5);
    HeadlessAddAddress(0x1F00u, NULL, &g_flag, 1);
    HeadlessAddAddress(0x1F10u, "g_count", &g_count, (int)sizeof g_count);

    g_actual = fopen(actualPath, "w");
    if (g_actual == NULL) {
        perror(actualPath);
        return 1;
    }
    startArgs[0] = "headless";
    startArgs[1] = "--replay";
    startArgs[2] = replayPath;
    startArgs[3] = "--out";
    startArgs[4] = argv[1];
    if (!PlatformStart(5, startArgs)) {
        fprintf(stderr, "headless: PlatformStart failed\n");
        return 1;
    }
    Expect(g_flag == 3, __LINE__, "set 0x1F00 char 3 did not write the registered global");
    Expect(g_count == 9, __LINE__, "set g_count int 9 did not write the named global");
    Expect(g_seed == 77, __LINE__, "set 0x97A7C int 77 did not call RtSrand");
    Expect(HeadlessMicroseconds() == 0, __LINE__, "the clock is not 0 at PlatformStart");
    CheckReplayLines(folder);

    RunOps(opsPath);
    PlatformStop();
    fclose(g_actual);
    g_actual = NULL;

    CompareFiles(expectedPath, actualPath, "the events and results differ from the oracle");
    CompareFiles(expectedPicturesPath, picturesPath, "pictures.txt differs from the oracle");
#ifdef TEST_WATCHDOG
    CheckWatchdog(argv[0], folder, argv[2]);
#endif

    if (g_failures) {
        fprintf(stderr, "headless: %d of %d checks failed\n", g_failures, g_checks);
        return 1;
    }
    printf("headless: %d checks passed\n", g_checks);
    return 0;
}
