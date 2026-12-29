/* The calls of Watcom's library that a modern C library lacks or that take a DOS file name. */
#ifndef HST_PLATFORM_PORT_DOS_H
#define HST_PLATFORM_PORT_DOS_H

#include <stddef.h>
#include <stdio.h>
#include <sys/stat.h>
#include <time.h>

/* The game's streams. The original closes a stream a second time in places, which Watcom's library answers with an
 * error and a modern one with a crash. */
FILE *HstFopen(const char *name, const char *mode);
int HstFclose(FILE *file);

/* time(). The headless build answers with the clock of tools/oracle, which the game seeds rand with. */
time_t HstTime(time_t *result);

/* Watcom's sleep(). */
void HstSleep(unsigned int seconds);

/* malloc with zeroed memory: the game reads fields that it never writes, and its heap is zero there. */
void *HstMalloc(unsigned int size);
/* free, which also takes what the original gives it when a sound slot has no data: a null pointer less 42 bytes. */
void HstFree(void *block);

int HstOpen(const char *name, int flags, ...);
int HstStat(const char *name, struct stat *info);

/* Watcom's qsort: it is not stable, so equal keys come out in the library's order (libc.c). */
void HstQsort(void *base, size_t num, size_t width, int (*compare)(const void *, const void *));
int stricmp(const char *first, const char *second);
int strnicmp(const char *first, const char *second, size_t count);
char *strset(char *text, int value);
int cprintf(const char *format, ...);

#endif
