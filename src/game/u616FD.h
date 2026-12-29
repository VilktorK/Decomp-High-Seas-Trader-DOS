#ifndef HST_U616FD_H
#define HST_U616FD_H

#include "types.h"

/* 0x61C70 */
void OpenAnimStream ARGS((char *fileName, char *inputBuf, char *frameBuf));
/* 0x61DC5 */
void AdvanceAnimFrame ARGS((void));
/* 0x61E87 */
void CloseAnimStream ARGS((void));
/* 0x61ECC */
void ApplySequencePalette ARGS((int sequence, int palette));
/* 0x61FB6 */
void DecodeXorFrame ARGS((char *frame, char *data, int dataSize, int *spareUnk1, int *spareUnk2, int *spareUnk3, int *spareUnk4));
/* 0x620FD */
void DecodeRleFrame ARGS((char *frame, char *data, int dataSize));
/* 0x62198 */
void CallSequenceHookUnk ARGS((int sequence));
/* 0x621A3 */
void SplitOffset640Unk ARGS((int offset, int *column, int *row));
/* 0x621D1 */
void InitAnimState ARGS((void));
/* 0x6221E */
void FreeAnimState ARGS((void));
/* 0x62279 */
void AllocAnimState ARGS((int sequenceCount, int paletteCount));
/* 0x622E3 */
void FadePalette ARGS((char *from, char *to, int stepDelay));
/* 0x62382 */
void *AddAnimPalette ARGS((void));

/* No other file of the original declares these functions, so its calls of them have the result type int. */
#if !defined(__WATCOMC__) || defined(FILE_U616FD)
/* 0x616FD */
char PlayAnimation ARGS((char *fileName, int startDelay, int spareUnk, int hookFlagUnk, char *frameBuf, char *inputBuf, char useAnimDir));
#endif

#endif
