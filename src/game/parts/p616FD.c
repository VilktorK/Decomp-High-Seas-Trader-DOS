/* Part p616FD. */
#include <assert.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "hst.h"
#include "disk.h"

/* FUNCTION: HST 0x000616FD */
char PlayAnimation(char *fileName, int startDelay, int spareUnk, int hookFlag, char *buf1, char *buf2,
                   char useAnimDir)
{
    char result;
    int lastCycleLast;
    int lastCycleFirst;
    int palette;
    char path[128];
    int buf1Owned;
    int buf2Owned;
    int sequenceCount;
    int spareBox[4];
    FILE *file;
    int i;
    unsigned int now;
    unsigned int deadline;

    spareBox[3] = 999999;
    spareBox[2] = 999999;
    spareBox[1] = -1;
    spareBox[0] = -1;
    palette = 0;
    buf1Owned = 0;
    buf2Owned = 0;
    lastCycleFirst = -2;
    lastCycleLast = -2;
    result = 0;
    if (useAnimDir != 0)
        sprintf(path, "anims\\%s", fileName);
    InitAnimState();
    SetVgaPalette(g_blackPalette);
    if (buf1 == NULL) {
        buf1Owned = 1;
        buf1 = malloc(64000);
#line 1116 "animbldr.c"
        assert(buf1 != NULL);
    }
    if (buf2 == NULL) {
        buf2Owned = 1;
        buf2 = malloc(64000);
#line 1123 "animbldr.c"
        assert(buf2 != NULL);
    }
    file = fopen(path, "rb");
    if (file == NULL) {
        cprintf("Unable to open animation file (%s)\r\n", path);
        exit(1);
    }
    DISK_READ32(&sequenceCount, 4, 1, file);
    DISK_READ32(&g_animPaletteCount, 4, 1, file);
    AllocAnimState(sequenceCount, g_animPaletteCount);
    for (i = 0; i < g_animPaletteCount; i++)
        DISK_READ8(g_animPalettes[i], 768, 1, file);
    for (i = 0; i < sequenceCount; i++)
        DISK_READ_RECORD(&g_animSequences[i], 52, 1, file, AnimSequence);
    memset(buf1, 0, 64000);
    memset(buf2, 0, 64000);
    fseek(file, g_animSequences[0].dataOffset, 0);
    DISK_READ8(buf1, g_animSequences[0].dataSize, 1, file);
    ShowSurface(buf1);
    delay(startDelay);
    ApplySequencePalette(0, 0);
    if (g_animSequences[0].cycleFlagUnk != 0) {
        lastCycleFirst = g_animSequences[0].cycleFirstUnk;
        lastCycleLast = g_animSequences[0].cycleLastUnk;
    }
    now = time(NULL);
    deadline = now;
    deadline += g_animSequences[0].frameDelay / 1000;
    while (now < deadline)
        now = time(NULL);

    for (i = 1; i < sequenceCount; i++) {
        HW_PACE(33400, 2);
        if (hookFlag != 0 && g_animSequences[0].hookUnk > -1)
            CallSequenceHookUnk(i);
        fseek(file, g_animSequences[i].dataOffset, 0);
        DISK_READ8(buf2, g_animSequences[i].dataSize, 1, file);
        DecodeXorFrame(buf1, buf2, g_animSequences[i].dataSize, &spareBox[3], &spareBox[2], &spareBox[1],
                       &spareBox[0]);
        if (g_animSequences[i].hasPalette != 0 && g_animSequences[i].fadeInFlag != 0)
            SetVgaPalette(g_blackPalette);
        if (g_animSequences[i].hasPalette != 0)
            palette = g_animSequences[i].paletteNum;
        ShowSurface(buf1);
        ApplySequencePalette(i, palette);
        if (g_animSequences[i].cycleFlagUnk != 0) {
            if (g_animSequences[i].cycleFirstUnk != lastCycleFirst
                || g_animSequences[i].cycleLastUnk != lastCycleLast) {
                lastCycleFirst = g_animSequences[i].cycleFirstUnk;
                lastCycleLast = g_animSequences[i].cycleLastUnk;
            }
        }
        if (kbhit() || g_mouseLeftHeld != 0 || g_mouseRightHeld != 0) {
            if (kbhit())
                getch();
            result = 1;
            CloseSoundStream();
            break;
        }
        if (g_animSequences[i].frameDelay > 1000) {
            unsigned int waitNow;
            unsigned int waitEnd;

            waitNow = time(NULL);
            waitEnd = waitNow;
            waitEnd += g_animSequences[i].frameDelay / 1000;
            while (waitNow < waitEnd) {
                waitNow = time(NULL);
                if (kbhit() || g_mouseLeftHeld != 0 || g_mouseRightHeld != 0) {
                    if (kbhit())
                        getch();
                    result = 1;
                    CloseSoundStream();
                    break;
                }
            }
        } else {
            delay(g_animSequences[i].frameDelay);
        }
        if (kbhit() || g_mouseLeftHeld != 0 || g_mouseRightHeld != 0) {
            if (kbhit())
                getch();
            result = 1;
            CloseSoundStream();
            break;
        }
        delay(g_delayTable[DELAY_ANIM_FRAME]);
    }
    if (buf1Owned != 0)
        free(buf1);
    if (buf2Owned != 0)
        free(buf2);
    FreeAnimState();
    fclose(file);
    return result;
}

/* FUNCTION: HST 0x00061C70 */
void OpenAnimStream(char *fileName, char *inputBuf, char *frameBuf)
{
    int paletteCount;

    strset(g_anim.fileName, 0);
    strcpy(g_anim.fileName, fileName);
    g_anim.inputBuf = inputBuf;
    g_anim.frameBuf = frameBuf;
    g_anim.frameIndex = 0;
    if (g_animTableFile == NULL)
        g_animTableFile = fopen(fileName, "rb");
    if (g_animDataFile == NULL)
        g_animDataFile = fopen(fileName, "rb");
    if (g_animTableFile == NULL || g_animDataFile == NULL)
        QuitToDos();
    DISK_READ32(&g_anim.frameCount, 4, 1, g_animTableFile);
    DISK_READ32(&paletteCount, 4, 1, g_animTableFile);
    fseek(g_animTableFile, paletteCount * 768, 1);
    g_anim.tableOffset = ftell(g_animTableFile);
    memset(g_anim.inputBuf, 0, 64000);
    memset(g_anim.frameBuf, 0, 64000);
    DISK_READ_RECORD(&g_anim.frame, 52, 1, g_animTableFile, AnimSequence);
    fseek(g_animDataFile, g_anim.frame.dataOffset, 0);
    DISK_READ8(g_anim.frameBuf, g_anim.frame.dataSize, 1, g_animDataFile);
}

/* FUNCTION: HST 0x00061DC5 */
void AdvanceAnimFrame(void)
{
    g_anim.frameIndex = g_anim.frameIndex + 1;
    if (g_anim.frameIndex == g_anim.frameCount) {
        g_anim.frameIndex = 0;
        fseek(g_animTableFile, g_anim.tableOffset, 0);
    }
    DISK_READ_RECORD(&g_anim.frame, 52, 1, g_animTableFile, AnimSequence);
    fseek(g_animDataFile, g_anim.frame.dataOffset, 0);
    DISK_READ8(g_anim.inputBuf, g_anim.frame.dataSize, 1, g_animDataFile);
    if (g_anim.frameIndex > 0)
        DecodeXorFrame(g_anim.frameBuf, g_anim.inputBuf, g_anim.frame.dataSize, NULL, NULL, NULL, NULL);
    else
        CopySurface(g_anim.inputBuf, g_anim.frameBuf);
}

/* FUNCTION: HST 0x00061E87 */
void CloseAnimStream(void)
{
    if (g_animTableFile != NULL) {
        fclose(g_animTableFile);
        g_animTableFile = NULL;
    }
    if (g_animDataFile != NULL) {
        fclose(g_animDataFile);
        g_animDataFile = NULL;
    }
}

/* FUNCTION: HST 0x00061ECC */
void ApplySequencePalette(int sequence, int palette)
{
    int fadeDelay;

    if (g_animSequences[sequence].fadeInFlag != 0) {
        fadeDelay = g_animSequences[sequence].fadeDelay;
        FadeInPalette(g_animPalettes[palette], fadeDelay);
        g_lastPaletteNum = palette;
    } else if (g_animSequences[sequence].fadeOutFlag != 0) {
        cputs("Fade out not implemented\r\n");
        if (getch() == 'q')
            exit(-1);
    } else if (g_animSequences[sequence].fadeFromLastFlag != 0) {
#define old_palnum g_lastPaletteNum
#define NumPalettes g_animPaletteCount
#line 1411 "animbldr.c"
        assert(old_palnum > -1 && old_palnum < NumPalettes);
#undef NumPalettes
#undef old_palnum
        FadePalette(g_animPalettes[g_lastPaletteNum], g_animPalettes[palette],
                    g_animSequences[sequence].fadeDelay);
        g_lastPaletteNum = palette;
    } else if (g_animSequences[sequence].hasPalette != 0) {
        SetVgaPalette(g_animPalettes[palette]);
        g_lastPaletteNum = palette;
    }
}

/* FUNCTION: HST 0x00061FB6 */
void DecodeXorFrame(char *frame, char *data, int dataSize, int *spareUnk1, int *spareUnk2, int *spareUnk3,
                    int *spareUnk4)
{
    int count;
    int in;
    int out_ctr;
    int k;
    unsigned char code;
    unsigned char value;

#define MAX_COMP_BUFFER_SIZE 64000
    in = 0;
    out_ctr = 0;
    count = 0;
    for (; count < dataSize;) {
        code = data[in++];
        if (code > 0x80) {
            value = data[in++];
            for (k = 0; k < (256 - code) + 1; k++) {
                if (value != 0) {
#line 1446 "animbldr.c"
                    assert(out_ctr >= 0);
#line 1447 "animbldr.c"
                    assert(out_ctr < MAX_COMP_BUFFER_SIZE);
                    frame[out_ctr] ^= value;
                }
                out_ctr++;
                if (out_ctr == 64000)
                    return;
            }
            count++;
        } else {
            for (k = 0; k < code + 1; k++) {
                value = data[in++];
                if (value != 0) {
#line 1469 "animbldr.c"
                    assert(out_ctr >= 0);
#line 1470 "animbldr.c"
                    assert(out_ctr < MAX_COMP_BUFFER_SIZE);
                    frame[out_ctr] ^= value;
                }
                out_ctr++;
                if (out_ctr == 64000)
                    return;
            }
            count += code + 1;
        }
        count++;
    }
#undef MAX_COMP_BUFFER_SIZE
}

/* FUNCTION: HST 0x000620FD */
void DecodeRleFrame(char *frame, char *data, int dataSize)
{
    int count;
    int in;
    int out;
    int k;
    unsigned char code;
    unsigned char value;

    in = 0;
    out = 0;
    count = 0;
    for (; count < dataSize;) {
        code = data[in++];
        if (code > 0x80) {
            value = data[in++];
            for (k = 0; k < (256 - code) + 1; k++) {
                if (value != 0)
                    frame[out] = value;
                out++;
            }
            count++;
        } else {
            for (k = 0; k < code + 1; k++) {
                value = data[in++];
                if (value != 0)
                    frame[out] = value;
                out++;
            }
            count += code + 1;
        }
        count++;
    }
}

/* FUNCTION: HST 0x00062198 */
void CallSequenceHookUnk(int sequence)
{
}

/* FUNCTION: HST 0x000621A3 */
void SplitOffset640Unk(int offset, int *column, int *row)
{
    *column = offset % 640;
    *row = offset / 640;
}

/* FUNCTION: HST 0x000621D1 */
void InitAnimState(void)
{
    if (g_animSetupFlag != 1) {
        memset(g_blackPalette, 0, 768);
        g_animSequences = NULL;
        g_animSetupFlag = 1;
        g_animSequenceCount = 0;
        g_value97448Unk = 0;
        g_animPaletteCount = 0;
    }
}

/* FUNCTION: HST 0x0006221E */
void FreeAnimState(void)
{
    int i;

#define animation_setup g_animSetupFlag
#define yes 1
#line 1594 "animbldr.c"
    assert(animation_setup == yes);
#undef yes
#undef animation_setup
    g_animSetupFlag = 0;
    for (i = 0; i < g_animPaletteCount; i++)
        free(g_animPalettes[i]);
    free(g_animSequences);
}

/* FUNCTION: HST 0x00062279 */
void AllocAnimState(int sequenceCount, int paletteCount)
{
    int i;

    g_animSequenceCount = sequenceCount;
    g_animSequences = malloc(sequenceCount * 52);
    if (g_animSequences == NULL) {
        cputs("Out of memory allocating for animation sequences");
        exit(1);
    }
    for (i = 0; i < paletteCount; i++) {
        g_animPalettes[i] = malloc(768);
        if (g_animPalettes[i] == NULL) {
            cputs("Ran out of memory allocating for animation palette");
            exit(1);
        }
    }
}

/* FUNCTION: HST 0x000622E3 */
void FadePalette(char *from, char *to, int stepDelay)
{
    int diff[768];
    unsigned int i;
    int done;

    done = 0;
    for (i = 0; i < 768; i++)
        diff[i] = from[i] - to[i];
    while (!done) {
        done = 1;
        for (i = 0; i < 768; i++) {
            if (diff[i] > -1) {
                if (from[i] > to[i])
                    from[i]--;
            } else {
                if (from[i] < to[i])
                    from[i]++;
            }
            if (from[i] != to[i])
                done = 0;
        }
        SetVgaPalette(from);
        delay(stepDelay);
    }
}
