/* union REGS and struct SREGS come from hw.h. */
#ifndef HST_COMPAT_I86_H
#define HST_COMPAT_I86_H
#include "../../hw.h"
#include "../../platform.h"
/* The interrupt lock of the Miles library is the lock of the audio thread. */
#define _disable() PlatformLockAudio()
#define _enable() PlatformUnlockAudio()
#endif
