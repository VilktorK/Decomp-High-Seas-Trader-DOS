/* The variables of the original file m762A0. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "miles/miles.h"

char g_gtlFilenamePrefix[128] = "SAMPLE";
int g_sequenceServiceBusy = 0;
int g_sequenceLocked = 0;
TimbreRequest g_timbreRequest = { { 84, 73, 77, 66, 0, 0, 0, 4, 1, 0 }, -1, -1 };

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
char *g_sysexCursor;
int g_eventChannel;
Sequence *g_currentSequence;
int g_noteSlot;
int g_sequencesLeft;
int g_sequenceTickPeriodUnk;
int g_metaValueUnk;
unsigned int g_eventStatus;
int g_trackEnded;
int g_eventLength;
int g_metaType;
TimbreChunk g_timbreChunk;
