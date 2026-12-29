#include <conio.h>
#include <stdlib.h>

#include "hst.h"

/* AddAnimPalette: the function has no caller or address reference in HST.EXE, so it may never run.
 * Its failure path ends in the exit block that AllocAnimState (0x62279, part p60F90) shares: `call cputs_;
 * mov eax, 1; jmp exit_` at 0x622AD. Watcom shares that block only inside one source file, and this part does
 * not contain AllocAnimState, so the failure path here holds the block itself (10 bytes longer than the original's
 * `mov eax, message; jmp 0x622AD`). Every other byte of the function matches. Joined after p60F90 in unit u5DB71
 * (the order of data/map/parts.csv), the failure path shares that block and the function matches. */
/* FUNCTION: HST 0x00062382 */
void *AddAnimPalette(void)
{
    char *palette;

    palette = malloc(0x300);
    if (palette == NULL) {
        cputs("Ran out of memory allocating for animation palette");
        exit(1);
    }
    g_animPalettes[g_animPaletteCount] = palette;
    g_value97448Unk++;
    g_animPaletteCount++;
    return palette;
}
