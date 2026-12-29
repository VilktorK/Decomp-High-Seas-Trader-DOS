/* The place of the game's picture in the window. */
#ifndef MODS_DISPLAY_LAYOUT_H
#define MODS_DISPLAY_LAYOUT_H

#ifdef __cplusplus
extern "C" {
#endif

#define PICTURE_WIDTH 320
#define PICTURE_ROWS 200
#define LAYOUT_LARGEST_MULTIPLE 16

enum {
    LAYOUT_TRUE,        /* a whole multiple of the picture, cut off when the window is smaller */
    LAYOUT_FIT,         /* as large as the window allows, in its own shape */
    LAYOUT_FILL,        /* the whole window, in its own shape: two sides are cut off */
    LAYOUT_STRETCH      /* the whole window, in the shape of the window */
};

typedef struct Layout {
    int scaling;
    int multiple;       /* of LAYOUT_TRUE; 0: the largest that fits, at least 1 */
    int square;         /* 1: 320 by 200 square pixels; 0: they fill a 4:3 picture, as on a monitor of 1995 */
} Layout;

/* All sizes are pixels. The picture is in the middle, so x and y are below 0 when it is larger than the window. */
void LayoutArea(const Layout *layout, int width, int height, int *x, int *y, int *w, int *h);

#ifdef __cplusplus
}
#endif

#endif
