/* The texts that the game drew, and which of their letters stand in a picture. Pictures have 320 by 200 pixels of one byte, an
 * index into the palette. A place in a picture is a number from 0 to PICTURE_SIZE: the row times 320 and the column.
 */
#ifndef MODS_TEXT_RUNS_H
#define MODS_TEXT_RUNS_H

#ifdef __cplusplus
extern "C" {
#endif

#define PICTURE_WIDTH 320
#define PICTURE_ROWS 200
#define PICTURE_SIZE (PICTURE_WIDTH * PICTURE_ROWS)
#define CELL_WIDTH 14
#define CELL_HEIGHT 10
#define RUN_LETTERS 256
#define RUNS_KEPT 1024

/* The game's side is compiled with its packed records. These records are the same on both sides. */
#pragma pack(push)
#pragma pack()

/* The ink of a pixel: this for a palette index that a letter writes, and 0 where it writes nothing. */
#define INK(index) (0x100 | (index))

/* One character with the pixels around it: its ink, and what the picture had below. */
typedef struct Letter {
    unsigned char code;
    unsigned char shown;    /* RunsFind: it stands in the picture */
    int x;                  /* the left column of its cell */
    int width;              /* the columns up to its last ink and one more, or 0 without ink */
    int inkCount;           /* RunsAdd counts the pixels with ink that are in the picture */
    unsigned short ink[CELL_HEIGHT][CELL_WIDTH];
    unsigned char below[CELL_HEIGHT][CELL_WIDTH];
} Letter;

/* One line of one text. */
typedef struct Run {
    int y;                  /* the top row of its cells */
    int height;
    int top;                /* the first and the last row of a capital letter in a cell */
    int base;
    int small;              /* the small capitals of buttons and tables */
    unsigned short inks[CELL_WIDTH * CELL_HEIGHT];      /* the inks of its font, up to a 0. The soft edges have their own */
    int count;
    unsigned int seen;      /* the last RunsFind that found it */
    Letter *letters;
} Run;

#pragma pack(pop)

/* Keeps a copy of a run, which the game is about to draw into the picture. The run has no pixels below yet: they come from the
 * picture, without the letters of earlier runs that stand there. */
void RunsAdd(const Run *run, const unsigned char *picture);

/* Finds the runs with letters that stand in the picture, and takes these letters out of it: their pixels become what is below.
 * Returns the number of runs in found, in the order in which they were drawn. over has a 1 for each pixel beside or on a found
 * letter that something else covers, and 0 elsewhere. */
int RunsFind(unsigned char *picture, const Run **found, unsigned char *over);

#ifdef __cplusplus
}
#endif

#endif
