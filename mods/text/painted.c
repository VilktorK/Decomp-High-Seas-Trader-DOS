/* Labels that are part of a picture: the headings, buttons and goods of the market and the plunder screen, and the headings of
 * the chart. When the game loads such a picture, its labels are noted as if DrawText had just drawn them.
 *
 * A label is a box and a text. The painted letters do not stand where the font would put them, so each letter gets an equal part
 * of the box: that is enough to see whether the label stands on the screen, and which part of it something covers.
 */
#include "hst.h"

#include "runs.h"

/* A kind of label: its rows, the first and the last row of its capital letters, and the colours of the surface below it. */
typedef struct LabelKind {
    int height;
    int top;
    int base;
    int small;
    int surfaceLow;
    int surfaceHigh;
} LabelKind;

typedef struct Label {
    char *file;
    LabelKind *kind;
    int y;
    int left;               /* the first column with ink, and the last */
    int right;
    char *text;
} Label;

/* Row 9 of a good is the line of the table, in a colour that the letters have too. */
#define LINE_ROW 9
#define LINE_COLOR 37

static LabelKind g_heading = { 5, 0, 4, 1, 224, 255 };
static LabelKind g_button = { 5, 0, 4, 1, 22, 28 };
static LabelKind g_good = { 10, 0, 6, 0, 224, 255 };
static LabelKind g_total = { 10, 1, 7, 0, 232, 255 };
static LabelKind g_chart = { 10, 1, 8, 0, 49, 55 };

static Label g_labels[] = {
    { "trade007.lbm", &g_heading, 8, 15, 57, "COMMODITIES" },
    { "trade007.lbm", &g_heading, 8, 93, 103, "BUY" },
    { "trade007.lbm", &g_heading, 8, 105, 123, "/SELL" },
    { "trade007.lbm", &g_heading, 8, 133, 161, "SELL FOR" },
    { "trade007.lbm", &g_heading, 8, 171, 209, "QTY AT PORT" },
    { "trade007.lbm", &g_heading, 8, 216, 252, "QTY ABOARD" },
    { "trade007.lbm", &g_heading, 8, 264, 288, "BUY FOR" },
    { "trade007.lbm", &g_total, 167, 14, 44, "Gold:" },
    { "trade007.lbm", &g_button, 168, 124, 139, "UNIT:" },
    { "trade007.lbm", &g_total, 167, 182, 257, "Tonnage used:" },
    { "trade007.lbm", &g_button, 182, 185, 199, "LOGS" },
    { "trade007.lbm", &g_button, 182, 212, 234, "ACCEPT" },
    { "trade007.lbm", &g_button, 182, 247, 270, "CANCEL" },
    { "trade007.lbm", &g_button, 182, 283, 301, "LEAVE" },
    { "plunder1.lbm", &g_heading, 8, 15, 57, "COMMODITIES" },
    { "plunder1.lbm", &g_heading, 8, 85, 107, "LEAVE/" },
    { "plunder1.lbm", &g_heading, 8, 109, 123, "TAKE" },
    { "plunder1.lbm", &g_heading, 8, 174, 206, "QTY AVAIL." },
    { "plunder1.lbm", &g_heading, 8, 216, 252, "QTY ABOARD" },
    { "plunder1.lbm", &g_good, 15, 20, 60, "Coffee" },
    { "plunder1.lbm", &g_good, 25, 20, 50, "Grain" },
    { "plunder1.lbm", &g_good, 35, 20, 53, "Sugar" },
    { "plunder1.lbm", &g_good, 45, 20, 44, "Tea" },
    { "plunder1.lbm", &g_good, 55, 20, 48, "Arms" },
    { "plunder1.lbm", &g_good, 65, 20, 56, "Cotton" },
    { "plunder1.lbm", &g_good, 75, 20, 51, "Wool" },
    { "plunder1.lbm", &g_good, 85, 20, 47, "Furs" },
    { "plunder1.lbm", &g_good, 95, 21, 51, "Ivory" },
    { "plunder1.lbm", &g_good, 105, 20, 65, "Jewelry" },
    { "plunder1.lbm", &g_good, 115, 20, 47, "Silk" },
    { "plunder1.lbm", &g_good, 125, 20, 57, "Spices" },
    { "plunder1.lbm", &g_good, 135, 20, 56, "Liquor" },
    { "plunder1.lbm", &g_good, 145, 20, 52, "Opium" },
    { "plunder1.lbm", &g_good, 155, 20, 69, "Tobacco" },
    { "plunder1.lbm", &g_total, 167, 182, 257, "Tonnage used:" },
    { "plunder1.lbm", &g_button, 182, 176, 199, "STRAND" },
    { "plunder1.lbm", &g_button, 182, 212, 234, "ACCEPT" },
    { "plunder1.lbm", &g_button, 182, 247, 270, "CANCEL" },
    { "chart1.lbm", &g_chart, 9, 217, 296, "Port selected" },
    { "chart1.lbm", &g_chart, 44, 223, 290, "Nationality" },
    { "chart1.lbm", &g_chart, 79, 246, 268, "Size" },
    { "chart1.lbm", &g_chart, 114, 237, 278, "Exports" },
    { "chart1.lbm", &g_chart, 149, 242, 273, "Event" }
};

int HstOriginal_LoadLbm(char *fileName, char *pixels, char *palette);

static int IsInk(Label *label, unsigned char *picture, int row, int x)
{
    int color = picture[(label->y + row) * PICTURE_WIDTH + x];

    if (row == LINE_ROW && color == LINE_COLOR)
        return 0;
    return color < label->kind->surfaceLow || color > label->kind->surfaceHigh;
}

/* The colour below a pixel with ink: that of the nearest pixel without ink in its row. */
static int Below(Label *label, unsigned char *picture, int row, int x)
{
    int away;

    for (away = 1;; away++) {
        if (x - away < label->left || !IsInk(label, picture, row, x - away))
            return picture[(label->y + row) * PICTURE_WIDTH + x - away];
        if (x + away > label->right || !IsInk(label, picture, row, x + away))
            return picture[(label->y + row) * PICTURE_WIDTH + x + away];
    }
}

static void NoteLabel(Label *label, unsigned char *picture)
{
    static Letter letters[RUN_LETTERS];
    static unsigned char clear[PICTURE_SIZE];
    LabelKind *kind = label->kind;
    int columns = label->right - label->left + 2;       /* with the empty one behind the last letter */
    int inks = 0, i, k, row, column;
    Run run;

    memset(&run, 0, sizeof run);
    run.y = label->y;
    run.height = kind->height;
    run.top = kind->top;
    run.base = kind->base;
    run.small = kind->small;
    run.count = strlen(label->text);
    run.letters = letters;
    memset(letters, 0, sizeof letters);
    memcpy(clear, picture, sizeof clear);
    for (i = 0; i < run.count; i++) {
        Letter *letter = &letters[i];
        int inked = 0;

        letter->code = label->text[i];
        letter->x = label->left + i * columns / run.count;
        letter->width = label->left + (i + 1) * columns / run.count - letter->x;
        for (row = 0; row < kind->height; row++)
            for (column = 0; column < letter->width; column++) {
                int place = (label->y + row) * PICTURE_WIDTH + letter->x + column;

                if (!IsInk(label, picture, row, letter->x + column))
                    continue;
                inked = 1;
                letter->ink[row][column] = INK(picture[place]);
                clear[place] = Below(label, picture, row, letter->x + column);
                for (k = 0; k < inks && run.inks[k] != INK(picture[place]); k++)
                    ;
                if (k == inks)
                    run.inks[inks++] = INK(picture[place]);
            }
#ifdef HST_HEADLESS
        if (!inked && letter->code != ' ') {
            fprintf(stderr, "mods/text: %s has no \"%s\" in its box\n", label->file, label->text);
            abort();
        }
#endif
    }
#ifndef HST_HEADLESS
    RunsAdd(&run, clear);
#endif
}

int LoadLbm(char *fileName, char *pixels, char *palette)
{
    int result = HstOriginal_LoadLbm(fileName, pixels, palette);
    int i;

    for (i = 0; i < sizeof g_labels / sizeof g_labels[0]; i++)
        if (strcmp(g_labels[i].file, fileName) == 0)
            NoteLabel(&g_labels[i], (unsigned char *)pixels);
    return result;
}
