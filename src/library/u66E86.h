#ifndef HST_U66E86_H
#define HST_U66E86_H

#include "types.h"

/* GLOBAL: HST 0x00097231 */
extern char g_digitalAllowedUnk;

/* 0x66E86 */
void UpdateArtPrice ARGS((void));
/* 0x66EC6 */
void InitShotState ARGS((void));
/* 0x66F5B */
void UpdateShots ARGS((void));
/* 0x67015 */
void DrawPortMenu ARGS((void));
/* 0x672CE */
void UpdateTurn ARGS((void));
/* 0x6797B */
void PlaceChartMarkers ARGS((int chartIndex));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U66E86)
/* 0x670F6 */
unsigned char RunPortMenu ARGS((void));
#endif

#endif
