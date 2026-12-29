/* The two files that the FM driver reads: the driver (DRIVERS\SBPRO2.MDI, whose tables the driver uses, read at FmStart)
 * and the timbre file (SAMPLE.OPL, the directory and the instrument records, opened by 0x501). Both are read in full,
 * through the game's file layer: RtFopen takes the DOS name, relative to the game folder, and DISK_READ8 the bytes.
 */
#include <stdio.h>
#include <string.h>

#include "disk.h"
#include "runtime.h"
#include "fm_driver.h"

unsigned char g_fmImage[0x4000];
unsigned int g_fmImageSize;
unsigned char g_fmTimbreFile[65536];
unsigned int g_fmTimbreSize;

#define FM_DRIVER_NAME "DRIVERS\\SBPRO2.MDI"
/* The name that 0x501 opens: a NUL-terminated DOS name in the driver's data (0x02A0). The driver file holds zeros
 * there; the caller writes the name (FmSetTimbreName).
 */
#define FM_NAME_AT 0x2A0
/* The size of the driver file (16356 bytes) and the signature of the driver image (AIL3MDI and the end-of-file mark). */
#define FM_DRIVER_MIN_SIZE 0x3FE4
#define FM_DRIVER_SIGNATURE "AIL3MDI\x1A"

/* Reads the whole file name into buffer. Returns the number of bytes, or -1 when it is not there or is larger than the
 * buffer (the driver's files are small; a larger one is not read).
 */
static int ReadWholeFile(const char *name, unsigned char *buffer, unsigned int capacity)
{
    FILE *file = RtFopen(name, "rb");
    size_t count;
    int more;
    if (file == NULL)
        return -1;
    count = DISK_READ8(buffer, 1, capacity, file);
    more = count == capacity ? fgetc(file) : EOF;
    fclose(file);
    if (more != EOF)
        return -1;
    return (int)count;
}

/* FmStart: the driver image is read, and checked by its signature. Returns 1 when it is there. */
int FmReadDriverImage(void)
{
    int size;
    memset(g_fmImage, 0, sizeof g_fmImage);
    size = ReadWholeFile(FM_DRIVER_NAME, g_fmImage, sizeof g_fmImage);
    if (size < FM_DRIVER_MIN_SIZE || memcmp(g_fmImage, FM_DRIVER_SIGNATURE, 8) != 0) {
        g_fmImageSize = 0;
        return 0;
    }
    g_fmImageSize = (unsigned int)size;
    return 1;
}

/* The caller's write of the name that 0x501 opens: the bytes of name and a NUL at 0x02A0 of the driver's data. The
 * game's install writes SAMPLE.OPL (FmStart). A name longer than the image has room for is cut short.
 */
void FmSetTimbreName(const char *name)
{
    size_t room = sizeof g_fmImage - FM_NAME_AT;
    size_t length = strlen(name);
    if (length >= room)
        length = room - 1;
    memcpy(g_fmImage + FM_NAME_AT, name, length);
    g_fmImage[FM_NAME_AT + length] = 0;
}

/* 0x501 (0x3DFB): opens the name at 0x02A0, read only. An empty name is not opened (0x3E12 stores -1 in the
 * handle), and neither is a name the game folder does not have: the handle is -1 and the timbres cannot be read
 * (0x503 then returns 0 for a timbre it has to load). The result is 1 on every path, as the original's is.
 */
int FmOpenTimbreFile(void)
{
    const unsigned char *name = g_fmImage + FM_NAME_AT;
    int size = -1;
    if (name[0] != 0 && memchr(name, 0, sizeof g_fmImage - FM_NAME_AT) != NULL)
        size = ReadWholeFile((const char *)name, g_fmTimbreFile, sizeof g_fmTimbreFile);
    g_fm.timbreFileOpen = size >= 0;
    g_fmTimbreSize = size >= 0 ? (unsigned int)size : 0;
    return 1;
}
