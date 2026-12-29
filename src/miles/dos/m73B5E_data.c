/* The variables of the original file m73B5E. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "miles/miles.h"

int g_libraryMemoryLocked = 0;

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
Driver *g_driverHandles[16];
int g_driverIoUnk[6];
char g_errorMessage[256];
int g_preferences[18];
unsigned int g_savedInterruptFlags;
int g_ioEnvironment[6];
