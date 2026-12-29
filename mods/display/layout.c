#include "layout.h"

void LayoutArea(const Layout *layout, int width, int height, int *x, int *y, int *w, int *h)
{
    int rows = layout->square ? PICTURE_ROWS : 240;
    int wide = width * rows > height * PICTURE_WIDTH; /* the window is wider than the picture */
    int multiple = layout->multiple;

    switch (layout->scaling) {
    case LAYOUT_TRUE:
        if (multiple == 0) {
            multiple = wide ? height / rows : width / PICTURE_WIDTH;
        }
        if (multiple < 1) {
            multiple = 1;
        }
        *w = PICTURE_WIDTH * multiple;
        *h = rows * multiple;
        break;
    case LAYOUT_STRETCH:
        *w = width;
        *h = height;
        break;
    default:
        if (wide == (layout->scaling == LAYOUT_FIT)) { /* the height decides */
            *w = (height * PICTURE_WIDTH + rows / 2) / rows;
            *h = height;
        } else {
            *w = width;
            *h = (width * rows + PICTURE_WIDTH / 2) / PICTURE_WIDTH;
        }
        break;
    }
    *x = (width - *w) / 2;
    *y = (height - *h) / 2;
}
