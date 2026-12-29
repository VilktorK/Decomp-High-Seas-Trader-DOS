/* The variables of the original file u616FD. The DOS build compiles this file; the standalone game takes the start values
 * from it (tools/gendata.py). A variable marked here and not in a header is one that no code reads. */
#include <stdio.h>

#include "hst.h"

AnimSequence *g_animSequences = NULL;
int g_animSetupFlag = 0;
int g_value97448Unk = 0;
int g_animPaletteCount = 0;
/* GLOBAL: HST 0x00097450 */
char g_unused97450Unk[8] = { 0 };
int g_animSequenceCount = 0;
int g_lastPaletteNum = -1;

/* Without a value. build.py puts them into the original's order (docs/relink.md). */
char g_blackPalette[768];
char *g_animPalettes[20];
AnimState g_anim;
