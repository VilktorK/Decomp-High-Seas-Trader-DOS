/* SOURCES: mods/text/runs.c */
/* The texts that stand in a picture: found, taken out with the right pixels below, and lost when something covers them. The
 * letters here have 4 by 5 pixels with a shape of their own, and the picture below them has a pattern.
 */
#include <stdio.h>
#include <string.h>

#include "../../mods/text/runs.h"

#define WHITE 15
#define RED 4

static unsigned char g_screen[PICTURE_SIZE];
static unsigned char g_picture[PICTURE_SIZE];   /* after RunsFind */
static unsigned char g_over[PICTURE_SIZE];
static const Run *g_found[RUNS_KEPT];
static int g_failures;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

static int Surface(int place)
{
    return 100 + place % 7;
}

static void Clear(void)
{
    int place;

    for (place = 0; place < PICTURE_SIZE; place++) {
        g_screen[place] = (unsigned char)Surface(place);
    }
}

/* Notes a text and draws it, as the hook and the game do. */
static void Draw(const char *text, int x, int y, int color)
{
    static Letter letters[RUN_LETTERS];
    Run run;
    int i;
    int row;
    int column;

    memset(&run, 0, sizeof run);
    memset(letters, 0, sizeof letters);
    run.y = y;
    run.height = 6;
    run.base = 4;
    run.count = (int)strlen(text);
    run.letters = letters;
    for (i = 0; i < run.count; i++) {
        letters[i].code = (unsigned char)text[i];
        letters[i].x = x + 5 * i;
        letters[i].width = 5;
        for (row = 0; row < 5; row++) {
            for (column = 0; column < 4; column++) {
                if (column == 0 || (text[i] >> row & 1)) {
                    letters[i].ink[row][column] = (unsigned short)INK(color);
                }
            }
        }
    }
    RunsAdd(&run, g_screen);
    for (i = 0; i < run.count; i++) {
        for (row = 0; row < 5; row++) {
            for (column = 0; column < 4; column++) {
                if (letters[i].ink[row][column] != 0) {
                    g_screen[(y + row) * PICTURE_WIDTH + letters[i].x + column] = (unsigned char)color;
                }
            }
        }
    }
}

static void Fill(int x, int y, int width, int height, int color)
{
    int row;

    for (row = 0; row < height; row++) {
        memset(g_screen + (y + row) * PICTURE_WIDTH + x, color, (size_t)width);
    }
}

static int Find(void)
{
    memcpy(g_picture, g_screen, sizeof g_picture);
    return RunsFind(g_picture, g_found, g_over);
}

/* The letters of a found run that stand in the picture, the others as a dash. */
static const char *Shown(int index)
{
    static char text[RUN_LETTERS + 1];
    int i;

    for (i = 0; i < g_found[index]->count; i++) {
        text[i] = (char)(g_found[index]->letters[i].shown ? g_found[index]->letters[i].code : '-');
    }
    text[i] = 0;
    return text;
}

/* The pixels that are not those of the empty picture. */
static int Left(void)
{
    int count = 0;
    int place;

    for (place = 0; place < PICTURE_SIZE; place++) {
        count += g_picture[place] != Surface(place);
    }
    return count;
}

static int Over(void)
{
    int count = 0;
    int place;

    for (place = 0; place < PICTURE_SIZE; place++) {
        count += g_over[place];
    }
    return count;
}

int main(void)
{
    int i;

    Clear();
    CHECK(Find() == 0 && Left() == 0);

    /* A text, and the same text drawn a second time. */
    Draw("GOLD", 20, 30, WHITE);
    CHECK(Find() == 1 && strcmp(Shown(0), "GOLD") == 0 && Left() == 0 && Over() == 0);
    Draw("GOLD", 20, 30, WHITE);
    CHECK(Find() == 1 && Left() == 0);

    /* The same text in another colour above it, as a button that is pressed: one text, and no shadow of the first. */
    Draw("GOLD", 20, 30, RED);
    CHECK(Find() == 1 && strcmp(Shown(0), "GOLD") == 0 && g_found[0]->letters[0].ink[0][0] == INK(RED));
    CHECK(Left() == 0);

    /* A number that changes on a cleared surface. */
    Clear();
    Draw("100", 50, 60, WHITE);
    CHECK(Find() == 1);
    for (i = 0; i < 6; i++) {
        memset(g_screen + (60 + i) * PICTURE_WIDTH + 50, 200, 20);
    }
    Draw("75", 50, 60, WHITE);
    CHECK(Find() == 1 && strcmp(Shown(0), "75") == 0);
    CHECK(g_picture[60 * PICTURE_WIDTH + 50] == 200);

    /* Two texts at different places keep the order in which they were drawn. */
    Clear();
    Draw("SECOND", 100, 100, WHITE);
    Draw("FIRST", 100, 90, WHITE);
    CHECK(Find() == 2 && strcmp(Shown(0), "SECOND") == 0 && strcmp(Shown(1), "FIRST") == 0 && Left() == 0);

    /* A window covers the first two letters, and one row of the others: that row stays above the letters. */
    Clear();
    Draw("MARKET", 100, 100, WHITE);
    Fill(100, 100, 10, 6, 50);
    Fill(110, 100, 20, 1, 50);
    CHECK(Find() == 1 && strcmp(Shown(0), "--RKET") == 0);
    CHECK(Over() == 20 && g_over[100 * PICTURE_WIDTH + 110] == 1 && g_over[101 * PICTURE_WIDTH + 110] == 0);
    CHECK(Left() == 10 * 6 + 20);

    /* A surface in the colour of the ink is no letter. */
    Fill(100, 100, 40, 6, WHITE);
    CHECK(Find() == 0 && Left() == 40 * 6);

    /* Texts at the edges of the picture. */
    Clear();
    Draw("TOP", 0, 0, WHITE);
    Draw("END", 305, 196, WHITE);
    CHECK(Find() == 2 && Left() == 0);

    /* More texts than are kept: those go first that were not seen for the longest time. */
    Clear();
    Draw("STAYS", 200, 150, WHITE);
    for (i = 0; i <= RUNS_KEPT; i++) {
        char name[8];

        Fill(0, 0, 60, 6, 90);
        snprintf(name, sizeof name, "N%d", i);
        Draw(name, 0, 0, WHITE);
        CHECK(Find() == 2);
    }
    CHECK(strcmp(Shown(0), "STAYS") == 0);
    return g_failures != 0;
}
