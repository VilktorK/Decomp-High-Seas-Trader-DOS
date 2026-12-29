/* C library calls whose results the game depends on. The DOS game uses the Watcom 9.5 runtime, so
 * the portable build must give the same results on any host. Game code calls these instead of the
 * C library functions of the same names. The portable platform implements them.
 */
#ifndef HST_PLATFORM_RUNTIME_H
#define HST_PLATFORM_RUNTIME_H

#include <stdio.h>

/* The next pseudo-random number, 0 to 32767, in the sequence that Watcom 9.5 rand gives. */
int   RtRand(void);
/* Starts the random sequence again from seed, as srand does. */
void  RtSrand(unsigned seed);
/* The folder of the game files, from the command line. RtFopen looks there. */
void  RtSetGameFolder(const char *path);
/* The state of the random sequence, for the state checksums of the headless build. */
unsigned RtSeed(void);
/* The int value of value, truncated toward zero, as a C cast gives it. */
int   RtTruncate(double value);
/* sprintf: formats into text and returns the number of characters, with the Watcom 9.5 results. */
int   RtSprintf(char *text, const char *format, ...);
/* fscanf: reads from file and returns the number of items read, with the Watcom 9.5 results. */
int   RtFscanf(FILE *file, const char *format, ...);
/* fopen for a game file. name is the DOS file name the game uses. */
FILE *RtFopen(const char *name, const char *mode);
/* itoa: writes value in the given radix into text and returns text. */
char *RtItoa(int value, char *text, int radix);
/* Waits for the given number of milliseconds, as delay does. */
void  RtDelay(unsigned milliseconds);
/* The current clock, in the ticks that Watcom's clock gives, as a long. Used only for timing. */
long  RtClock(void);

#endif
