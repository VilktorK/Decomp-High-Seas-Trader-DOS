/* The variables of the original file m10010. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdlib.h>

#include "miles/miles.h"

int g_fileError = 0;
MallocFunc g_mallocFunc = malloc;
FreeFunc g_freeFunc = free;
