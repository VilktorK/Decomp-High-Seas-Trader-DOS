#ifndef HST_COMPAT_CONIO_H
#define HST_COMPAT_CONIO_H
#include "../../vga.h"
#define getch() VgaReadKey()
#define kbhit() VgaKeyPending()
int cputs(const char *text);
#endif
