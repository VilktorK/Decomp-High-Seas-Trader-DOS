/* The variables of the original file m6C8C2. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "miles/miles.h"

int g_logMemoryLocked = 0;

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
FILE *g_logFile;
int g_logEnabled;
int g_logNestedCalls;
volatile int g_logClockHours;
unsigned int g_logTimer;
int g_logCallDepth;
volatile int g_logClockSeconds;
volatile int g_logClockMinutes;
volatile int g_logClockHundredths;
char g_startTime[30];
