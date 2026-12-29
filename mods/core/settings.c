#include "settings.h"

#include <stdio.h>
#include <string.h>

#include "SDL.h"

#define SETTINGS_MAX 64

typedef struct Setting {
    const char *name;
    int *number;                /* NULL for a text */
    int low;
    int high;
    char *text;
    int size;
} Setting;

static Setting g_settings[SETTINGS_MAX];
static int g_settingCount;
static char *g_file;

static void AddSetting(const Setting *setting)
{
    SDL_assert_release(g_settingCount < SETTINGS_MAX);
    g_settings[g_settingCount++] = *setting;
}

void SettingInt(const char *name, int *value, int low, int high)
{
    Setting setting = { name, value, low, high, NULL, 0 };

    AddSetting(&setting);
}

void SettingText(const char *name, char *value, int size)
{
    Setting setting = { name, NULL, 0, 0, value, size };

    AddSetting(&setting);
}

/* Takes the value of a line, without the spaces around it. Returns 0 when it does not fit the setting. */
static int SetValue(const Setting *setting, const char *value, size_t length)
{
    char rest;
    int number;

    if (setting->text != NULL) {
        if (length >= (size_t)setting->size) {
            return 0;
        }
        memcpy(setting->text, value, length);
        setting->text[length] = '\0';
        return 1;
    }
    if (sscanf(value, "%d %c", &number, &rest) != 1 || number < setting->low || number > setting->high) {
        return 0;
    }
    *setting->number = number;
    return 1;
}

static void ReadLine(const char *line)
{
    size_t start = strspn(line, " \t");
    size_t name = strcspn(line + start, "= \t");
    size_t value = start + name + strspn(line + start + name, " \t");
    size_t end = strlen(line);
    int i;

    if (line[start] == '\0') {
        return;
    }
    if (line[value] == '=') {
        value++;
        value += strspn(line + value, " \t");
        while (end > value && (line[end - 1] == ' ' || line[end - 1] == '\t')) {
            end--;
        }
        for (i = 0; i < g_settingCount; i++) {
            if (strlen(g_settings[i].name) == name && strncmp(line + start, g_settings[i].name, name) == 0 &&
                SetValue(&g_settings[i], line + value, end - value)) {
                return;
            }
        }
    }
    fprintf(stderr, "settings: %s: left out: %s\n", g_file, line);
}

void SettingsLoad(const char *file)
{
    char *text;
    char *line;
    char *end;

    SDL_free(g_file);
    g_file = SDL_strdup(file);
    text = SDL_LoadFile(file, NULL);
    if (text == NULL) {
        return;
    }
    for (line = text; line != NULL; line = end) {
        end = strpbrk(line, "\r\n");
        if (end != NULL) {
            *end++ = '\0';
        }
        ReadLine(line);
    }
    SDL_free(text);
}

void SettingsSave(void)
{
    SDL_RWops *out = SDL_RWFromFile(g_file, "w");
    int i;

    for (i = 0; out != NULL && i < g_settingCount; i++) {
        const Setting *setting = &g_settings[i];
        char *line = NULL;
        int length = setting->text != NULL ? SDL_asprintf(&line, "%s = %s\n", setting->name, setting->text)
                                           : SDL_asprintf(&line, "%s = %d\n", setting->name, *setting->number);
        int written = length > 0 && SDL_RWwrite(out, line, (size_t)length, 1) == 1;

        SDL_free(line);
        if (!written) {
            break;
        }
    }
    if (out == NULL || SDL_RWclose(out) != 0 || i < g_settingCount) {
        fprintf(stderr, "settings: %s: not written: %s\n", g_file, SDL_GetError());
    }
}
