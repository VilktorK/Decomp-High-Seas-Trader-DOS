#include <stdio.h>

/* GLOBAL: HST 0x00097A6C */
extern int g_apiLocked;
/* GLOBAL: HST 0x000BC8B4 */
extern FILE *g_logFile;
/* GLOBAL: HST 0x000BC8B8 */
extern int g_debugLevel;
/* GLOBAL: HST 0x000BC8BC */
extern int g_systemIo;
/* GLOBAL: HST 0x000BC8C0 */
extern volatile int g_hours;
/* GLOBAL: HST 0x000BC8C4 */
extern int g_logIndirect;
/* GLOBAL: HST 0x000BC8C8 */
extern unsigned int g_logDepth;
/* GLOBAL: HST 0x000BC8CC */
extern volatile int g_seconds;
/* GLOBAL: HST 0x000BC8D0 */
extern volatile int g_minutes;
/* GLOBAL: HST 0x000BC8D4 */
extern volatile int g_ticks;

/* GLOBAL: HST 0x00010172 */
int __cdecl MssLockCode(void *start, void *end);
/* GLOBAL: HST 0x00010200 */
int __cdecl MssLockData(void *start, unsigned int length);
/* GLOBAL: HST 0x00071279 */
void __cdecl MssApiEnd(void);
/* GLOBAL: HST 0x000730F4 */
void __cdecl MssDisableInterrupts(void);
/* GLOBAL: HST 0x00073101 */
void __cdecl MssRestoreInterrupts(void);

/* FUNCTION: HST 0x0006C8C2 */
void MssInitApi(void)
{
    if (!g_apiLocked) {
        MssLockCode(MssInitApi, MssApiEnd);
        MssLockData(&g_debugLevel, 4);
        MssLockData(&g_systemIo, 4);
        MssLockData(&g_logFile, 4);
        MssLockData(&g_hours, 4);
        MssLockData(&g_minutes, 4);
        MssLockData(&g_seconds, 4);
        MssLockData(&g_ticks, 4);
        MssLockData(&g_logIndirect, 4);
        g_apiLocked = 1;
    }
}

/* FUNCTION: HST 0x0006C96A */
void __cdecl MssLogClock(void)
{
    if (g_hours != 99 || g_minutes != 59 || g_seconds != 59 || g_ticks != 99) {
        if (++g_ticks == 100) {
            g_ticks = 0;
            if (++g_seconds == 60) {
                g_seconds = 0;
                if (++g_minutes == 60) {
                    g_minutes = 0;
                    ++g_hours;
                }
            }
        }
    }
}

/* FUNCTION: HST 0x0006C9D6 */
int MssLogStamp(void)
{
    int hours, minutes, seconds, ticks;
    unsigned int i;

    MssDisableInterrupts();
    hours = g_hours;
    minutes = g_minutes;
    seconds = g_seconds;
    ticks = g_ticks;
    MssRestoreInterrupts();
    if (g_logDepth == 1) {
        fprintf(g_logFile, "[%.02u:%.02u:%.02u.%.02u] ", hours, minutes, seconds, ticks);
    } else {
        for (i = 0; i < 14; i++)
            fprintf(g_logFile, " ");
    }
    for (i = 1; i < g_logDepth; i++)
        fprintf(g_logFile, "\xfa");
    return 1;
}
