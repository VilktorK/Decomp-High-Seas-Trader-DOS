/* Part p67F2B, the last of unit u67A82: copies of a rectangle and of a sprite that run from right to left. */
#include <stddef.h>
#include "hst.h"

/* FUNCTION: HST 0x00067F2B */
int CopyMirroredRect(char *src, int srcX, int srcY, int width, int rows, char *dst, int dstX, int dstY)
{
    int row, col;

    if (src == NULL)
        return 1;
    if (dst == NULL)
        return 2;
    src = src + srcX + ((srcY << 8) + (srcY << 6)) + width - 1;
    dst = dst + dstX + ((dstY << 8) + (dstY << 6));
    for (row = 0; row < rows; row++) {
        for (col = 0; col < width; col++) {
            *dst = *src;
            dst++;
            src--;
        }
        src += 320 + width;
        dst += 320 - width;
    }
    return 0;
}

/* FUNCTION: HST 0x00067FB2 */
int DrawMirroredSprite(char *src, int srcX, int srcY, int width, int rows, char *dst, int dstX, int dstY)
{
    char pixel;
    int row, col;

    if (src == NULL)
        return 1;
    if (dst == NULL)
        return 2;
    src = src + srcX + ((srcY << 8) + (srcY << 6)) + width - 1;
    dst = dst + dstX + ((dstY << 8) + (dstY << 6));
    for (row = 0; row < rows; row++) {
        for (col = 0; col < width; col++) {
            pixel = *src;
            if (pixel != 0)
                *dst = pixel;
            dst++;
            src--;
        }
        src += 320 + width;
        dst += 320 - width;
    }
    return 0;
}
