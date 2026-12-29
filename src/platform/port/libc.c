/* The calls of Watcom's library that a modern C library lacks or that take a DOS file name. */
#include <ctype.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../platform.h"
#include "../vga.h"

#include "dos.h"
#include "../runtime.h"

/* Watcom allows this many open streams. */
#define STREAMS 64
static FILE *g_streams[STREAMS];

FILE *HstFopen(const char *name, const char *mode)
{
    int i;

    for (i = 0; i < STREAMS; i++)
        if (g_streams[i] == NULL)
            return g_streams[i] = RtFopen(name, mode);
    return NULL;
}

int HstFclose(FILE *file)
{
    int i;

    for (i = 0; i < STREAMS; i++)
        if (g_streams[i] == file && file != NULL) {
            g_streams[i] = NULL;
            return fclose(file);
        }
    return EOF;
}

time_t HstTime(time_t *result)
{
#ifdef HST_HEADLESS
    /* 1995-06-01 12:00 in Watcom's default time zone, US Eastern with daylight saving. Watcom reads the date, the
     * time and the date again, a millisecond each, and rounds to the nearest second. */
    time_t now;

    PlatformPoll();
    PlatformPoll();
    now = (time_t)802022400 + (time_t)((PlatformMilliseconds() + 500u) / 1000u);
    PlatformPoll();
#else
    time_t now = time(NULL);
#endif
    if (result != NULL)
        *result = now;
    return now;
}

/* A read of the DOS clock: the headless clock moves a millisecond at each. */
static unsigned int DosClock(void)
{
    PlatformPoll();
    return PlatformMilliseconds();
}

/* As Watcom's: it waits until the clock's second has changed `seconds` times, then until its hundredth is at least
 * the one at the call, which counts as 90 when it is higher. */
void HstSleep(unsigned int seconds)
{
    unsigned int now = DosClock();
    unsigned int hundredth = now % 1000 / 10;

    if (hundredth > 90)
        hundredth = 90;
    for (; seconds > 0; seconds--) {
        unsigned int second = now / 1000;

        do
            now = DosClock();
        while (now / 1000 == second);
    }
    do
        now = DosClock();
    while (now % 1000 / 10 < hundredth);
}

void *HstMalloc(unsigned int size)
{
    return calloc(size > 0 ? size : 1, 1);
}

/* PlaySoundEffect frees the data of a slot that has none: address 0 less the 42 bytes in front of the sound data. Watcom's
 * free reads the block's header there, at the top of memory. The low bit of the header says that the block is in use, and
 * it is 0 there (the end of the BIOS ROM, or nothing), so free returns. */
void HstFree(void *block)
{
    if ((uintptr_t)block <= (uintptr_t)-1 - 4096)
        free(block);
}

int HstOpen(const char *name, int flags, ...)
{
    /* The low two bits are the access mode in Watcom's flags as on the host. */
    FILE *file = RtFopen(name, (flags & 3) == 0 ? "rb" : "r+b");
    int handle;

    if (file == NULL && (flags & 3) != 0)
        file = RtFopen(name, "w+b");
    if (file == NULL)
        return -1;
    handle = dup(fileno(file));
    fclose(file);
    return handle;
}

int HstStat(const char *name, struct stat *info)
{
    int handle = HstOpen(name, 0);
    int result;

    if (handle < 0)
        return -1;
    result = fstat(handle, info);
    close(handle);
    return result;
}

int HstFileLength(int handle)
{
    struct stat info;

    return fstat(handle, &info) == 0 ? (int)info.st_size : -1;
}

int strnicmp(const char *first, const char *second, size_t count)
{
    for (; count > 0; count--, first++, second++) {
        int a = tolower((unsigned char)*first), b = tolower((unsigned char)*second);

        if (a != b || a == 0)
            return a - b;
    }
    return 0;
}

int stricmp(const char *first, const char *second)
{
    return strnicmp(first, second, (size_t)-1);
}

char *strset(char *text, int value)
{
    memset(text, value, strlen(text));
    return text;
}

/* Exchanges width bytes at first and second. */
static void HstQsortSwap(char *first, char *second, size_t width)
{
    while (width-- > 0) {
        char saved = *first;

        *first++ = *second;
        *second++ = saved;
    }
}

/* Watcom's qsort, step for step as CLIB3R.LIB has it in the DOS game (0x7165A, the sort of the trading log's port
 * prices): the middle element moves to the front as the pivot, the elements that compare less or equal are packed in
 * front of it, the equal ones stay in the middle and are not sorted again, the smaller part is sorted first and the
 * larger one waits on a stack of 32. Equal keys therefore come out in the library's order, which glibc's qsort, a
 * stable merge sort, does not give. */
void HstQsort(void *base, size_t num, size_t width, int (*compare)(const void *, const void *))
{
    char *lo;
    char *p;
    char *slot;
    char *right;
    char *lostk[32];
    size_t histk[32];
    size_t n;
    size_t i;
    size_t last;
    size_t k;
    size_t depth;
    int r;

    if (num <= 1)
        return;
    lo = base;
    n = num;
    depth = 0;
    for (;;) {
        if (n > 1) {
            p = lo + width;
            if (n == 2) {
                if (compare(lo, p) > 0)
                    HstQsortSwap(lo, p, width);
            } else {
                HstQsortSwap(lo, lo + (n >> 1) * width, width);
                slot = lo;
                i = 0;
                last = 0;
                for (k = 1; k < n; k++, p += width) {
                    r = compare(p, lo);
                    if (r <= 0) {
                        slot += width;
                        i++;
                        if (k != i)
                            HstQsortSwap(p, slot, width);
                    }
                    if (r != 0)
                        last = i;
                }
                if (!(i == n - 1 && last == 0)) {
                    if (i != 0)
                        HstQsortSwap(lo, slot, width);
                    n = n - i - 1;
                    if (i != last)
                        i = last + 1;
                    right = slot + width;
                    if (i < n) {
                        lostk[depth] = right;
                        histk[depth] = n;
                        n = i;
                    } else {
                        lostk[depth] = lo;
                        histk[depth] = i;
                        lo = right;
                    }
                    depth++;
                    continue;
                }
            }
        }
        if (depth == 0)
            return;
        depth--;
        lo = lostk[depth];
        n = histk[depth];
    }
}

/* Console output in text mode: the game writes error messages this way. */
int cputs(const char *text)
{
    return fputs(text, stderr) < 0;
}

int cprintf(const char *format, ...)
{
    va_list arguments;
    int written;

    va_start(arguments, format);
    written = vfprintf(stderr, format, arguments);
    va_end(arguments);
    return written;
}
