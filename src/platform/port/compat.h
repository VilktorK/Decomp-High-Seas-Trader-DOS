/* Force-included in every game, library and Miles file of the portable build: the Watcom keywords, the runtime
 * calls that must give Watcom's results, and Watcom's structure packing. The source files stay as the DOS build
 * compiles them. */
#ifndef HST_PLATFORM_PORT_COMPAT_H
#define HST_PLATFORM_PORT_COMPAT_H

/* The system headers first, so that the packing below does not change their structures. */
#include <ctype.h>
#include <fcntl.h>
#include <limits.h>
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <time.h>
#if HST_PACK == 4
#include <unistd.h>             /* the Miles sources call close, read, write, lseek and isatty */
#endif

#include "hw.h"
#include "platform.h"
#include "vga.h"
#include "runtime.h"
#include "port/dos.h"

#define __cdecl
#define __far

#define fopen(name, mode) HstFopen(name, mode)
#define fclose(file) HstFclose(file)
#define sprintf RtSprintf
#define fscanf RtFscanf
#define rand() RtRand()
#define srand(seed) RtSrand(seed)
#define itoa(value, text, radix) RtItoa(value, text, radix)
#define delay(milliseconds) RtDelay(milliseconds)
#define clock() RtClock()
#define malloc HstMalloc
#define free HstFree
#define time(result) HstTime(result)
#define sleep(seconds) HstSleep(seconds)
#define open HstOpen
#define stat(name, info) HstStat(name, info)
#define qsort(base, num, width, compare) HstQsort(base, num, width, compare)

/* -zp1 for the game and the library, -zp4 for Miles (data/flags.csv). */
#if HST_PACK == 1
#pragma pack(1)
#elif HST_PACK == 4
#pragma pack(4)
#endif

#endif
