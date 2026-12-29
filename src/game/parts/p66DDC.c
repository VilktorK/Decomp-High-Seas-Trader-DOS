#include <conio.h>

#include "hst.h"

/* FUNCTION: HST 0x00066DDC */
char *PlayDigiClip(char *fileName, char nation)
{
    char path[128];
    /* The result stays in EAX from entry to return. void * takes fileName, the FILE * of fopen and the int of
       StartSoundStream without a warning. */
    void *result;

    HW_WRITE_TEXT(fileName);
    result = fileName;
    if (g_digitalAllowedUnk != 0 && g_digitalOff == 0) {
        if (nation != -1) {
            switch (nation) {
            case 0:
                *fileName = 't';
                break;
            case 1:
                *fileName = 'p';
                break;
            case 2:
            case 4:
                *fileName = 's';
                break;
            case 3:
                *fileName = 'q';
            }
        }
        sprintf(path, "rawdigi\\%s", fileName);
        g_saveFile = fopen(path, "rb");
        result = g_saveFile;
        if (g_saveFile != NULL) {
            fclose(g_saveFile);
            /* StartSoundStream's int status is the result, as the original returns it from EAX. */
            result = (void *)StartSoundStream(fileName);
        }
    }
    return result;
}
