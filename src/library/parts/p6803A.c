/* Part p6803A, the first of unit u6803A: the palette cycle and fade steps, the timer, keyboard and mouse handlers, and
 * MakeFileName, at 0x6803A to 0x68635. The game locks this code in memory, because interrupts run it: the first function
 * of the file, MarkLockedCodeStartUnk, and the last one, at 0x6C144, are empty and only mark its ends. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hst.h"

/* The mouse callback (INT 33h function 0Ch) is entered with AX = condition mask, DX = vertical position,
 * BX = button state and CX = horizontal position. Watcom passes the first four arguments in EAX, EDX, EBX and ECX,
 * so the handler takes them in that order, and the code reads AX, CX and DX and returns with retf (u6803A.h declares
 * it so). */

/* The interrupt handlers call the old vector with _chain_intr (Watcom's runtime call, `call _chain_intr_`). The
 * portable build has no chain call in platform/hw.h; there the old vector is a plain function pointer (NULL until
 * the game installs one). */
#ifdef __WATCOMC__
#define CHAIN_INTERRUPT(vector) _chain_intr(vector)
#else
#define CHAIN_INTERRUPT(vector) \
    do {                        \
        if ((vector) != NULL)   \
            (vector)();         \
    } while (0)
#endif

/* FUNCTION: HST 0x0006803A */
void MarkLockedCodeStartUnk(void)
{
}

/* The palette cycle and fade steps are called far (push cs; call) from the timer handler and return with retf.
 * The original was built without the stack check from here to MakeFileName (0x68045 to 0x68634). */
#ifdef __WATCOMC__
#pragma off (check_stack)
#endif

/* FUNCTION: HST 0x00068045 */
void HST_FAR StepPaletteCycleUnk(void)
{
    g_colorDstPtrUnk = g_paletteCycles[g_paletteRecordIndex].lastColorPtr;
    g_colorSrcPtrUnk = g_colorDstPtrUnk - 3;
    g_savedColorByte0Unk = g_colorDstPtrUnk[0];
    g_savedColorByte1Unk = g_colorDstPtrUnk[1];
    g_savedColorByte2Unk = g_colorDstPtrUnk[2];
    g_colorUploadPtrUnk = g_paletteCycles[g_paletteRecordIndex].firstColorPtr;
    g_cycleShiftCount = g_paletteCycles[g_paletteRecordIndex].shiftCount;
    g_colorLoopIndexUnk = 0;
    while (g_colorLoopIndexUnk < g_cycleShiftCount) {
        g_colorDstPtrUnk[0] = g_colorSrcPtrUnk[0];
        g_colorDstPtrUnk[1] = g_colorSrcPtrUnk[1];
        g_colorDstPtrUnk[2] = g_colorSrcPtrUnk[2];
        g_colorSrcPtrUnk -= 3;
        g_colorDstPtrUnk -= 3;
        g_colorLoopIndexUnk++;
    }
    g_colorUploadPtrUnk[0] = g_savedColorByte0Unk;
    g_colorUploadPtrUnk[1] = g_savedColorByte1Unk;
    g_colorUploadPtrUnk[2] = g_savedColorByte2Unk;
    g_cycleFirstIndex = g_paletteCycles[g_paletteRecordIndex].firstIndex;
    g_cycleLastIndex = g_paletteCycles[g_paletteRecordIndex].lastIndex;
    for (g_colorLoopIndexUnk = g_cycleFirstIndex; g_colorLoopIndexUnk <= g_cycleLastIndex; g_colorLoopIndexUnk++) {
        HW_OUT(0x3C8, g_colorLoopIndexUnk);
        while (!(HW_IN(0x3DA) & 9))
            ;
        HW_OUT(0x3C9, *g_colorUploadPtrUnk++);
        HW_OUT(0x3C9, *g_colorUploadPtrUnk++);
        HW_OUT(0x3C9, *g_colorUploadPtrUnk++);
    }
    g_paletteCycles[g_paletteRecordIndex].delayCounter = g_paletteCycles[g_paletteRecordIndex].stepDelay;
}

/* FUNCTION: HST 0x00068237 */
void HST_FAR StepPaletteFadeUnk(void)
{
    g_paletteFades[g_paletteRecordIndex].toggleUnk ^= 1;
    if (g_paletteFades[g_paletteRecordIndex].toggleUnk != 0) {
        g_colorSrcPtrUnk = g_paletteFades[g_paletteRecordIndex].colorPtrUnk;
        HW_OUT(0x3C8, g_paletteFades[g_paletteRecordIndex].dacIndex);
        while (!(HW_IN(0x3DA) & 9))
            ;
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
    } else {
        g_colorSrcPtrUnk = g_paletteFades[g_paletteRecordIndex].altColorPtrUnk;
        HW_OUT(0x3C8, g_paletteFades[g_paletteRecordIndex].dacIndex);
        while (!(HW_IN(0x3DA) & 9))
            ;
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
        HW_OUT(0x3C9, *g_colorSrcPtrUnk++);
    }
    g_paletteFades[g_paletteRecordIndex].delayCounter = g_paletteFades[g_paletteRecordIndex].stepDelay;
}

/* FUNCTION: HST 0x00068365 */
void HW_INTERRUPT HandleTimerInterrupt(void)
{
    if (g_paletteHoldUnk != 0) {
        for (g_paletteRecordIndex = 0; g_paletteRecordIndex < 10; g_paletteRecordIndex++) {
            if (g_paletteCycles[g_paletteRecordIndex].stateUnk != 0) {
                if (g_paletteCycles[g_paletteRecordIndex].delayCounter != 0)
                    g_paletteCycles[g_paletteRecordIndex].delayCounter--;
                else
                    StepPaletteCycleUnk();
            }
        }
    }
    if (g_paletteDirty != 0) {
        for (g_paletteRecordIndex = 0; g_paletteRecordIndex < 10; g_paletteRecordIndex++) {
            if (g_paletteFades[g_paletteRecordIndex].dirtyUnk != 0) {
                if (g_paletteFades[g_paletteRecordIndex].delayCounter != 0)
                    g_paletteFades[g_paletteRecordIndex].delayCounter--;
                else
                    StepPaletteFadeUnk();
            }
        }
    }
    g_timerTickCount++;
    CHAIN_INTERRUPT(g_oldTimerVector);
}

/* FUNCTION: HST 0x0006847F */
void HW_INTERRUPT HandleKeyboardInterrupt(void)
{
    CHAIN_INTERRUPT(g_oldKeyboardVector);
}

/* FUNCTION: HST 0x0006849C */
void HW_MOUSE_CALLBACK HandleMouseEvent(unsigned short mask, unsigned short y, unsigned short buttons, unsigned short x)
{
    if (g_mouseHandlerBusy != 0)
        return;
    g_mouseHandlerBusy = 1;
    g_mouseEventMask = mask;
    if (g_mouseScale == 2)
        g_mouseX = x >> 1;
    else
        g_mouseX = x;
    g_mouseY = y;
    if (g_mouseEventMask > 1) {
        g_mouseRightUpUnk = g_mouseEventMask & 0x10;
        g_mouseRightDownUnk = g_mouseEventMask & 8;
        g_mouseLeftUpUnk = g_mouseEventMask & 4;
        g_mouseLeftDownUnk = g_mouseEventMask & 2;
        if (g_mouseRightUpUnk != 0) {
            if (g_mouseLeftUpUnk != 0)
                g_mouseLeftUpLatchUnk = 1;
            else
                g_mouseLeftUpLatchUnk = 0;
        }
        if (g_mouseRightDownUnk != 0) {
            if (g_mouseLeftDownUnk != 0)
                g_mouseRightDownLatchUnk = 1;
            else
                g_mouseRightDownLatchUnk = 0;
        }
        if (g_mouseRightDownUnk != 0)
            g_mouseRightHeld = 1;
        else if (g_mouseRightUpUnk != 0 && g_mouseRightHeld != 0)
            g_mouseRightHeld = 0;
        if (g_mouseLeftDownUnk != 0)
            g_mouseLeftHeld = 1;
        else if (g_mouseLeftUpUnk != 0 && g_mouseLeftHeld != 0)
            g_mouseLeftHeld = 0;
        if (g_mouseRightDownLatchUnk != 0)
            g_mouseRightDownHeldUnk = 1;
        else if (g_mouseLeftUpLatchUnk != 0 && g_mouseRightDownHeldUnk != 0)
            g_mouseRightDownHeldUnk = 0;
    }
    if (g_mouseEventMask == 1)
        g_mouseDirty = 1;
    g_mouseHandlerBusy = 0;
}

#ifdef __WATCOMC__
#pragma on (check_stack)
#endif

/* FUNCTION: HST 0x00068635 */
void MakeFileName(char *dest, char *baseName, char *extension)
{
    while (*baseName != 0 && *baseName != '.')
        *dest++ = *baseName++;
    *dest++ = '.';
    while (*extension != 0)
        *dest++ = *extension++;
    *dest = 0;
}
