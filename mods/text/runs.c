#include "runs.h"

#include <stdlib.h>
#include <string.h>

static Run *g_runs[RUNS_KEPT]; /* the oldest first */
static int g_runCount;
static unsigned int g_time;

/* The place of a pixel of a letter, or -1 outside the picture. */
static int PlaceOf(const Run *run, const Letter *letter, int row, int column)
{
    int place = (run->y + row) * PICTURE_WIDTH + letter->x + column;

    return place < 0 || place >= PICTURE_SIZE ? -1 : place;
}

/* Whether a letter stands in a picture: at least half of its ink is there, and at least half of the pixels beside it are as
 * they were. A plain surface in the colour of the ink is no letter. Pixels that a newer letter has (taken) do not count for
 * this one. */
static int Stands(const Run *run, const Letter *letter, const unsigned char *picture, const unsigned char *taken)
{
    int missing = 0;
    int beside = 0;
    int besideThere = 0;
    int row;
    int column;

    for (row = 0; row < run->height; row++) {
        for (column = 0; column < letter->width; column++) {
            int place = PlaceOf(run, letter, row, column);

            if (place < 0) {
                continue;
            }
            if (letter->ink[row][column] != 0) {
                missing += taken[place] || INK(picture[place]) != letter->ink[row][column];
                if (missing * 2 > letter->inkCount) {
                    return 0;
                }
            } else if (!taken[place]) {
                beside++;
                besideThere += picture[place] == letter->below[row][column];
            }
        }
    }
    return letter->inkCount > 0 && besideThere * 2 >= beside;
}

static int SameRun(const Run *a, const Run *b)
{
    int i;

    if (a->y != b->y || a->count != b->count) {
        return 0;
    }
    for (i = 0; i < a->count; i++) {
        if (a->letters[i].code != b->letters[i].code || a->letters[i].x != b->letters[i].x ||
            memcmp(a->letters[i].ink, b->letters[i].ink, sizeof a->letters[i].ink) != 0) {
            return 0;
        }
    }
    return 1;
}

static void Remove(int index)
{
    free(g_runs[index]->letters);
    free(g_runs[index]);
    g_runCount--;
    memmove(g_runs + index, g_runs + index + 1, (size_t)(g_runCount - index) * sizeof g_runs[0]);
}

/* What is below the letters of the runs in a picture. Older runs do not matter where a newer one covers them. */
static void ClearRuns(unsigned char *picture)
{
    unsigned char taken[PICTURE_SIZE] = { 0 };
    int i;
    int k;
    int row;
    int column;

    for (i = g_runCount - 1; i >= 0; i--) {
        const Run *run = g_runs[i];

        for (k = 0; k < run->count; k++) {
            const Letter *letter = &run->letters[k];

            if (!letter->shown) {
                continue;
            }
            for (row = 0; row < run->height; row++) {
                for (column = 0; column < letter->width; column++) {
                    int place = PlaceOf(run, letter, row, column);

                    if (place >= 0 && letter->ink[row][column] != 0 && !taken[place]) {
                        taken[place] = 1;
                        if (INK(picture[place]) == letter->ink[row][column]) {
                            picture[place] = letter->below[row][column];
                        }
                    }
                }
            }
        }
    }
}

static int Overlap(const Run *a, const Run *b)
{
    const Letter *lastA = &a->letters[a->count - 1];
    const Letter *lastB = &b->letters[b->count - 1];

    return a->y < b->y + b->height && b->y < a->y + a->height && a->letters[0].x < lastB->x + CELL_WIDTH &&
           b->letters[0].x < lastA->x + CELL_WIDTH;
}

/* Marks the letters that stand in the picture, from the newest run to the oldest: of all runs, or of those that overlap one. */
static void MarkRuns(const unsigned char *picture, const Run *near)
{
    unsigned char taken[PICTURE_SIZE] = { 0 };
    int i;
    int k;
    int row;
    int column;

    for (i = g_runCount - 1; i >= 0; i--) {
        Run *run = g_runs[i];
        int all = near == NULL || Overlap(run, near);

        for (k = 0; k < run->count; k++) {
            Letter *letter = &run->letters[k];

            letter->shown = (unsigned char)(all && Stands(run, letter, picture, taken));
        }
        for (k = 0; k < run->count; k++) {
            const Letter *letter = &run->letters[k];

            for (row = 0; letter->shown && row < run->height; row++) {
                for (column = 0; column < letter->width; column++) {
                    int place = PlaceOf(run, letter, row, column);

                    if (place >= 0 && letter->ink[row][column] != 0) {
                        taken[place] = 1;
                    }
                }
            }
        }
    }
}

void RunsAdd(const Run *run, const unsigned char *picture)
{
    unsigned char clear[PICTURE_SIZE];
    Run *kept;
    int i;
    int k;
    int row;
    int column;

    memcpy(clear, picture, sizeof clear);
    MarkRuns(clear, run);
    ClearRuns(clear);

    for (i = 0; i < g_runCount && !SameRun(g_runs[i], run); i++) {
    }
    if (i < g_runCount) {
        Remove(i);
    } else if (g_runCount == RUNS_KEPT) {
        int oldest = 0;

        for (i = 1; i < g_runCount; i++) {
            if (g_time - g_runs[i]->seen > g_time - g_runs[oldest]->seen) {
                oldest = i;
            }
        }
        Remove(oldest);
    }

    kept = malloc(sizeof *kept);
    *kept = *run;
    kept->seen = g_time;
    kept->letters = malloc((size_t)run->count * sizeof *kept->letters);
    memcpy(kept->letters, run->letters, (size_t)run->count * sizeof *kept->letters);
    for (k = 0; k < kept->count; k++) {
        Letter *letter = &kept->letters[k];

        letter->inkCount = 0;
        for (row = 0; row < kept->height; row++) {
            for (column = 0; column < letter->width; column++) {
                int place = PlaceOf(kept, letter, row, column);

                if (place >= 0) {
                    letter->below[row][column] = clear[place];
                    letter->inkCount += letter->ink[row][column] != 0;
                }
            }
        }
    }
    g_runs[g_runCount++] = kept;
}

int RunsFind(unsigned char *picture, const Run **found, unsigned char *over)
{
    unsigned char before[PICTURE_SIZE];
    int count = 0;
    int i;
    int k;
    int row;
    int column;

    g_time++;
    memcpy(before, picture, sizeof before);
    memset(over, 0, PICTURE_SIZE);
    MarkRuns(before, NULL);
    ClearRuns(picture);
    for (i = 0; i < g_runCount; i++) {
        Run *run = g_runs[i];
        int any = 0;

        for (k = 0; k < run->count; k++) {
            const Letter *letter = &run->letters[k];

            for (row = 0; letter->shown && row < run->height; row++) {
                for (column = 0; column < letter->width; column++) {
                    int place = PlaceOf(run, letter, row, column);

                    if (place >= 0 && picture[place] == before[place] && before[place] != letter->below[row][column]) {
                        over[place] = 1;
                    }
                }
            }
            any |= letter->shown;
        }
        if (any) {
            run->seen = g_time;
            found[count++] = run;
        }
    }
    return count;
}
