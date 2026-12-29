/* Notes each text that the game draws, before the original function draws it. DrawText and DrawTextInColor here stand in the
 * place of the originals (MOD_HOOKS in mod.cmake), and work out the place of each letter in the same way.
 *
 * The headless build has no window and keeps no runs. There each call compares the picture that the original made with the
 * letters that were noted, and stops the program at a difference, so the replays prove the places.
 */
#include "hst.h"

#include "hook.h"
#include "runs.h"

int HstOriginal_DrawText(char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap);
int HstOriginal_DrawTextInColor(int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap);

/* DrawText copies the pixels of the font; it has no colour. */
#define OWN_COLORS (-1)
#define SMALL_CELL 6

static Letter g_letters[RUN_LETTERS];
static Run g_run;
static unsigned char *g_surface;
#ifdef HST_HEADLESS
static unsigned char g_expected[PICTURE_SIZE];
#endif

/* The run of the letters since the last call. */
static void EndRun(void)
{
    if (g_run.count > 0) {
#ifdef HST_HEADLESS
        int i, row, column;

        for (i = 0; i < g_run.count; i++)
            for (row = 0; row < g_run.height; row++)
                for (column = 0; column < CELL_WIDTH; column++) {
                    int place = (g_run.y + row) * PICTURE_WIDTH + g_letters[i].x + column;

                    if (g_letters[i].ink[row][column] != 0 && place >= 0 && place < PICTURE_SIZE)
                        g_expected[place] = (unsigned char)g_letters[i].ink[row][column];
                }
#else
        RunsAdd(&g_run, g_surface);
#endif
    }
    g_run.count = 0;
}

static void AddLetter(int color, FontTable *font, int c, int x)
{
    int width = color == OWN_COLORS ? font->cellWidth : font->advance[c];
    char *glyph = font->glyph[c];
    Letter *letter;
    int row, column;

    if (g_run.count == RUN_LETTERS)
        EndRun();
    letter = &g_letters[g_run.count++];
    memset(letter, 0, sizeof *letter);
    letter->code = c;
    letter->x = x;
    if (glyph == NULL)
        return;
    for (row = 0; row < font->cellHeight; row++)
        for (column = 0; column < width; column++) {
            int ink = (unsigned char)glyph[row * PICTURE_WIDTH + column];

            if (ink == 0)
                continue;
            letter->ink[row][column] = INK(color == OWN_COLORS ? ink : color);
            if (letter->width < column + 2)
                letter->width = column + 2;
        }
    if (letter->width > font->cellWidth)
        letter->width = font->cellWidth;
}

/* The H tells the rows of a capital letter, and the inks of the font. */
static void StartRun(int color, FontTable *font)
{
    char *glyph = font->glyph['H'];
    int inks = 0, row, column;

    g_run.letters = g_letters;
    g_run.count = 0;
    g_run.height = font->cellHeight;
    g_run.small = font->cellHeight == SMALL_CELL;
    g_run.top = font->cellHeight;
    g_run.base = 0;
    memset(g_run.inks, 0, sizeof g_run.inks);
    for (row = 0; row < font->cellHeight; row++)
        for (column = 0; column < font->cellWidth; column++)
            if (glyph[row * PICTURE_WIDTH + column] != 0) {
                if (row < g_run.top)
                    g_run.top = row;
                g_run.base = row;
                g_run.inks[inks++] = INK(color == OWN_COLORS ? (unsigned char)glyph[row * PICTURE_WIDTH + column] : color);
            }
}

/* The steps of DrawText and DrawTextInColor (src/library/parts/p699F9.c). Only DrawText moves f, j and y. */
static void Note(int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    int moves = color == OWN_COLORS;
    char c;

    if (text == NULL || font == NULL || surface == NULL)
        return;
    if (clip == NULL)
        clip = &g_defaultClipRect;
    if (x + font->cellWidth - 1 > clip->right) {
        x = clip->left;
        y += font->cellHeight;
    }
    if (y < clip->top || y + font->cellHeight - 1 > clip->bottom)
        return;
    if (x < clip->left) {
        while (*text != 0) {
            x += font->cellWidth;
            text++;
            if (x > clip->left)
                break;
        }
    }
    g_surface = (unsigned char *)surface;
    StartRun(color, font);
    g_run.y = y;
    for (c = *text++; c != 0;) {
        if (moves && (c == 'f' || c == 'j' || c == 'y') && x > 2)
            x--;
        AddLetter(color, font, c, x);
        x += font->advance[c];
        if (moves && c == 'f' && x > 2)
            x--;
        c = *text++;
        if (x + font->advance[c] - 1 > clip->right) {
            if (wrap == 0)
                break;
            EndRun();
            x = clip->left;
            y += font->cellHeight;
            g_run.y = y;
            if (y + font->cellHeight - 1 > clip->bottom)
                break;
        }
    }
    EndRun();
}

static void Before(int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
#ifdef HST_HEADLESS
    if (surface != NULL)
        memcpy(g_expected, surface, sizeof g_expected);
#endif
    Note(color, text, font, surface, x, y, clip, wrap);
}

static void After(char *text, char *surface)
{
#ifdef HST_HEADLESS
    if (surface != NULL && memcmp(g_expected, surface, sizeof g_expected) != 0) {
        fprintf(stderr, "mods/text: the letters of \"%s\" were noted at another place\n", text);
        abort();
    }
#endif
}

int DrawText(char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    int result;

    Before(OWN_COLORS, text, font, surface, x, y, clip, wrap);
    result = HstOriginal_DrawText(text, font, surface, x, y, clip, wrap);
    After(text, surface);
    return result;
}

int DrawTextInColor(int color, char *text, FontTable *font, char *surface, int x, int y, Rect *clip, int wrap)
{
    int result;

    Before(color & 0xFF, text, font, surface, x, y, clip, wrap);
    result = HstOriginal_DrawTextInColor(color, text, font, surface, x, y, clip, wrap);
    After(text, surface);
    return result;
}

int PointerLift(unsigned char *picture, unsigned char *pointer)
{
    Sprite *sprite;
    int pass, row, column;

    if (g_mouseShown == 0 || g_mouseSprites == NULL)
        return 0;
    sprite = &g_mouseSprites[g_mouseId];
    memset(pointer, 0, PICTURE_SIZE);
    for (pass = 0; pass < 2; pass++)            /* first look whether all of it is there, then take it out */
        for (row = 0; row < g_cursorBackHeight; row++)
            for (column = 0; column < g_cursorBackWidth; column++) {
                int place = (g_cursorBackY + row) * PICTURE_WIDTH + g_cursorBackX + column;
                int ink = (unsigned char)sprite->pixels[row * PICTURE_WIDTH + column];
                int below = (unsigned char)g_cursorBackground[row * g_cursorBackWidth + column];

                if (pass == 0) {
                    if (picture[place] != (ink != 0 ? ink : below))
                        return 0;
                } else if (ink != 0) {
                    pointer[place] = ink;
                    picture[place] = below;
                }
            }
    return 1;
}
