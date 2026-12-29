/* SOURCES: mods/display/layout.c */
/* The place of the picture for each scaling, in a wide, a tall and a small window. */
#include <stdio.h>

#include "../../mods/display/layout.h"

static int g_failures;

static void Check(int scaling, int multiple, int square, int width, int height, int x, int y, int w, int h)
{
    Layout layout;
    int gotX, gotY, gotW, gotH;

    layout.scaling = scaling;
    layout.multiple = multiple;
    layout.square = square;
    LayoutArea(&layout, width, height, &gotX, &gotY, &gotW, &gotH);
    if (gotX != x || gotY != y || gotW != w || gotH != h) {
        fprintf(stderr, "scaling %d, multiple %d, square %d in %d x %d: %d x %d at %d, %d, not %d x %d at %d, %d\n", scaling,
                multiple, square, width, height, gotW, gotH, gotX, gotY, w, h, x, y);
        g_failures++;
    }
}

int main(void)
{
    /* A wide window: the monitor. */
    Check(LAYOUT_TRUE, 0, 0, 2560, 1440, 320, 0, 1920, 1440);
    Check(LAYOUT_TRUE, 0, 1, 2560, 1440, 160, 20, 2240, 1400);
    Check(LAYOUT_TRUE, 2, 0, 2560, 1440, 960, 480, 640, 480);
    Check(LAYOUT_FIT, 0, 0, 2560, 1440, 320, 0, 1920, 1440);
    Check(LAYOUT_FIT, 0, 1, 2560, 1440, 128, 0, 2304, 1440);
    Check(LAYOUT_FILL, 0, 0, 2560, 1440, 0, -240, 2560, 1920);
    Check(LAYOUT_FILL, 0, 1, 2560, 1440, 0, -80, 2560, 1600);
    Check(LAYOUT_STRETCH, 0, 0, 2560, 1440, 0, 0, 2560, 1440);
    /* A tall window. */
    Check(LAYOUT_TRUE, 0, 0, 1000, 1500, 20, 390, 960, 720);
    Check(LAYOUT_FIT, 0, 0, 1000, 1500, 0, 375, 1000, 750);
    Check(LAYOUT_FILL, 0, 0, 1000, 1500, -500, 0, 2000, 1500);
    Check(LAYOUT_STRETCH, 0, 1, 1000, 1500, 0, 0, 1000, 1500);
    /* A window smaller than the picture: only fit and stretch show all of it. */
    Check(LAYOUT_TRUE, 0, 0, 200, 120, -60, -60, 320, 240);
    Check(LAYOUT_TRUE, 3, 0, 640, 480, -160, -120, 960, 720);
    Check(LAYOUT_FIT, 0, 0, 200, 120, 20, 0, 160, 120);
    Check(LAYOUT_STRETCH, 0, 0, 200, 120, 0, 0, 200, 120);
    return g_failures != 0;
}
