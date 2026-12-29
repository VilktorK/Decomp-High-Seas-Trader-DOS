#include <stdio.h>

/* GLOBAL: HST 0x000B067C */
extern int g_sample;
/* GLOBAL: HST 0x000B8EE3 */
extern char g_sampleLoaded;
/* GLOBAL: HST 0x000AD9D4 */
extern char g_sampleBuffer[];

/* GLOBAL: HST 0x0006FEB8 */
extern void __cdecl MssStopUnk(char *name);
/* GLOBAL: HST 0x0006F358 */
extern int __cdecl MssLoadUnk(char *path, void *buffer);

/* FUNCTION: HST 0x00010DE4 */
void LoadSample(char *name)
{
    char path[128];

    sprintf(path, "drivers\\%s", name);
    MssStopUnk("SAMPLE");
    g_sample = MssLoadUnk(path, g_sampleBuffer);
    g_sampleLoaded = 1;
}
