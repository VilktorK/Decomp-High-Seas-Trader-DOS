/* The settings of the mods: whole numbers and texts with a name, kept in a text file with one line "name = value" for each. */
#ifndef MODS_CORE_SETTINGS_H
#define MODS_CORE_SETTINGS_H

#ifdef __cplusplus
extern "C" {
#endif

/* Names a setting. Its value is the default until SettingsLoad finds a number from low to high in the file. */
void SettingInt(const char *name, int *value, int low, int high);
/* The same for a text of one line, with room for size bytes. */
void SettingText(const char *name, char *value, int size);

/* Reads the file, when there is one. A line that names no setting, or a value that does not fit, is left out with a message.
 * SettingsSave writes the same file. */
void SettingsLoad(const char *file);
void SettingsSave(void);

#ifdef __cplusplus
}
#endif

#endif
