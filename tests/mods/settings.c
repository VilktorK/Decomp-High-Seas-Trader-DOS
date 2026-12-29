/* SOURCES: mods/core/settings.c */
/* LIBS: sdl2 */
/* The settings file: defaults without a file, saved and read again, and lines that are left out. */
#include <stdio.h>
#include <string.h>

#include "SDL.h"

#include "../../mods/core/settings.h"

static int g_failures;

#define CHECK(condition)                                                        \
    do {                                                                        \
        if (!(condition)) {                                                     \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition); \
            g_failures++;                                                       \
        }                                                                       \
    } while (0)

static void WriteText(const char *file, const char *text)
{
    FILE *out = fopen(file, "wb");

    fputs(text, out);
    fclose(out);
}

int main(int argc, char **argv)
{
    char file[1024];
    char *text;
    int scaling = 2;
    int size = 0;
    char path[16] = "";

    (void)argc;
    snprintf(file, sizeof file, "%s/settings.ini", argv[1]);
    remove(file);
    SettingInt("window.scaling", &scaling, 0, 3);
    SettingInt("window.size", &size, 0, 16);
    SettingText("audio.file", path, sizeof path);

    SettingsLoad(file); /* there is none: the defaults stay */
    CHECK(scaling == 2 && size == 0 && path[0] == '\0');

    scaling = 1;
    size = 5;
    SettingsSave();
    text = SDL_LoadFile(file, NULL);
    CHECK(text != NULL && strcmp(text, "window.scaling = 1\nwindow.size = 5\naudio.file = \n") == 0);
    SDL_free(text);
    scaling = 0;
    size = 0;
    SettingsLoad(file);
    CHECK(scaling == 1 && size == 5);

    /* The lines of Windows, spaces, and an empty line are fine. The rest is left out, and the next line still counts. */
    WriteText(file, "window.scaling=3\r\n\r\n  window.size =  7  ");
    SettingsLoad(file);
    CHECK(scaling == 3 && size == 7);
    WriteText(file, "window.scaling = 4\nwindow.unknown = 1\nwindow.size = -1\nwindow.scaling\nwindow.scaling = 2 x\nwindow.size = 1\n");
    SettingsLoad(file);
    CHECK(scaling == 3 && size == 1);

    /* A text keeps its spaces, signs and letters. One that is too long is left out, and an empty one counts. */
    strcpy(path, "C:\\a = b\\\xC3\xBC 1");
    SettingsSave();
    path[0] = '\0';
    SettingsLoad(file);
    CHECK(strcmp(path, "C:\\a = b\\\xC3\xBC 1") == 0);
    WriteText(file, "audio.file = 0123456789012345\n");
    SettingsLoad(file);
    CHECK(path[0] == 'C');
    WriteText(file, "audio.file =\r\n");
    SettingsLoad(file);
    CHECK(path[0] == '\0');
    return g_failures != 0;
}
