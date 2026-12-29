/* SOURCES: src/platform/runtime/random_time.c */

/* Compares RtSrand, RtRand, RtSeed and RtTruncate with the vectors that random_time.py took from the original's
 * code in Unicorn, and checks RtDelay and RtClock against the platform calls. Run as:
 *     random_time <vector folder> <original folder>
 */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#include "platform.h"
#include "runtime.h"
#include "vga.h"

/* Stubs of the platform calls. They keep a virtual clock: a poll advances it by 1 ms, a wait by its length. */
static unsigned g_now = 1000;
static int g_polls;
static unsigned g_waited;
static int g_waits;
static unsigned g_lastWait;

void PlatformPoll(void)
{
    g_polls++;
    g_now++;
}

unsigned PlatformMilliseconds(void)
{
    return g_now;
}

void PlatformWait(unsigned milliseconds)
{
    g_waits++;
    g_waited += milliseconds;
    g_lastWait = milliseconds;
    g_now += milliseconds;
}

static int g_checks;
static int g_failures;

static void Expect(int ok, int line, const char *what)
{
    g_checks++;
    if (!ok) {
        g_failures++;
        if (g_failures <= 20)
            fprintf(stderr, "random_time.c:%d: %s\n", line, what);
    }
}

static int RunVectors(const char *path)
{
    char line[256];
    char text[64];
    char what[256];
    unsigned seed, state;
    int expectedValue, expectedInt, lineNo = 0;
    FILE *file = fopen(path, "r");

    if (file == NULL) {
        perror(path);
        return 0;
    }
    while (fgets(line, sizeof line, file) != NULL) {
        lineNo++;
        switch (line[0]) {
        case 'S':
            if (sscanf(line + 1, "%u %u", &seed, &state) != 2) {
                Expect(0, lineNo, "a bad S line");
                break;
            }
            RtSrand(seed);
            snprintf(what, sizeof what, "RtSeed() after RtSrand(%u) is not %u", seed, state);
            Expect(RtSeed() == state, lineNo, what);
            break;
        case 'R':
            if (sscanf(line + 1, "%d %u", &expectedValue, &state) != 2) {
                Expect(0, lineNo, "a bad R line");
                break;
            } else {
                int got = RtRand();
                snprintf(what, sizeof what, "RtRand() is %d, the original gives %d", got, expectedValue);
                Expect(got == expectedValue, lineNo, what);
                snprintf(what, sizeof what, "RtSeed() after RtRand() is %u, the original gives %u", RtSeed(),
                         state);
                Expect(RtSeed() == state, lineNo, what);
                Expect(got >= 0 && got <= 32767, lineNo, "RtRand() is outside 0 to 32767");
            }
            break;
        case 'T':
            if (sscanf(line + 1, "%63s %d", text, &expectedInt) != 2) {
                Expect(0, lineNo, "a bad T line");
                break;
            } else {
                int got = RtTruncate(strtod(text, NULL));
                snprintf(what, sizeof what, "RtTruncate(%s) is %d, the original gives %d", text, got, expectedInt);
                Expect(got == expectedInt, lineNo, what);
            }
            break;
        default:
            Expect(0, lineNo, "an unknown line");
            break;
        }
    }
    fclose(file);
    return 1;
}

static void CheckPlainCases(void)
{
    long before;

    /* The same truncation cases without the vectors, and the time functions. */
    Expect(RtTruncate(0.5) == 0, __LINE__, "RtTruncate(0.5) is not 0");
    Expect(RtTruncate(-0.5) == 0, __LINE__, "RtTruncate(-0.5) is not 0");
    Expect(RtTruncate(-2.9) == -2, __LINE__, "RtTruncate(-2.9) is not -2");
    Expect(RtTruncate(7.0) == 7, __LINE__, "RtTruncate(7.0) is not 7");
    Expect(RtTruncate(2147483648.0) == INT_MIN, __LINE__, "RtTruncate(2^31) is not INT_MIN");
    Expect(RtTruncate(-2147483648.5) == INT_MIN, __LINE__, "RtTruncate(-2^31 - 0.5) is not INT_MIN");
    Expect(RtTruncate(-2147483649.0) == INT_MIN, __LINE__, "RtTruncate(-2^31 - 1) is not INT_MIN");

    before = RtClock();
    Expect(before == 1001 && g_polls == 1, __LINE__, "RtClock() does not poll first and read after it");
    Expect(RtClock() == 1002, __LINE__, "RtClock() does not advance by the poll");
    RtDelay(50);
    Expect(g_waits == 1 && g_waited == 50 && g_lastWait == 50, __LINE__, "RtDelay(50) does not wait 50 ms");
    RtDelay(0);
    Expect(g_waits == 2 && g_lastWait == 0, __LINE__, "RtDelay(0) does not call PlatformWait(0)");
    Expect(RtClock() == 1002 + 50 + 1, __LINE__, "RtClock() does not count the waits");
}

int main(int argc, char **argv)
{
    char path[1024];

    if (argc < 3) {
        fprintf(stderr, "usage: random_time <vector folder> <original folder>\n");
        return 2;
    }
    if (snprintf(path, sizeof path, "%s/random_time.txt", argv[1]) >= (int)sizeof path) {
        fprintf(stderr, "the vector folder name is too long\n");
        return 2;
    }
    if (!RunVectors(path))
        return 1;
    CheckPlainCases();
    if (g_failures) {
        fprintf(stderr, "random_time: %d of %d checks failed\n", g_failures, g_checks);
        return 1;
    }
    printf("random_time: %d checks passed\n", g_checks);
    return 0;
}
