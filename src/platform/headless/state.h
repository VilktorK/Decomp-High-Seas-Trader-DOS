/* The state of the headless build, for its replays: the globals that pictures.txt checksums, the globals that the set
 * lines of a replay write, the files and options of a replay, the key wait, and the virtual clock. Only the headless
 * build includes this header.
 *
 * The registrations come before PlatformStart. pictures.txt checksums the registered globals in the order they were
 * registered, so register them in address order, as data/map/globals.csv has them.
 */
#ifndef HST_PLATFORM_HEADLESS_STATE_H
#define HST_PLATFORM_HEADLESS_STATE_H

#include <stddef.h>
#include <stdint.h>

/* Registers count scalars of elementSize bytes at data, for the state checksum. elementSize is 1, 2, 4 or 8. The
 * checksum reads the bytes in little-endian order on every host, so a big-endian host reverses each scalar. A struct
 * is registered field by field, in its order.
 */
void HeadlessAddState(const void *data, int elementSize, int count);

/* Registers a global of the original, for the set lines of a replay. address is its address in the original
 * (data/map/globals.csv), name its symbol (data/symbols) or NULL, size its size in bytes. A set line that gives a
 * name writes the global; one that gives an address writes the registered global that covers it. The seed of rand,
 * at 0x97A7C, is not a global: a set line on it calls RtSrand.
 */
void HeadlessAddAddress(uint32_t address, const char *name, void *data, int size);

/* The original's data segment as one block, from address base. A set line that no registered global covers, or that
 * writes past the end of a global that lies in the block, writes the block, as the emulator writes the original's
 * memory. byteAt gives the place of the byte that the original has at an offset: a big-endian host has it elsewhere. */
void HeadlessSetImage(uint32_t base, void *data, unsigned char *(*byteAt)(size_t at), size_t size);

/* The file of a file line of the replay for a DOS name, such as "SAVE.SAV", or NULL. The name is normalised as DOS
 * paths are (case, folders, drive). RtFopen gives the game this file.
 */
const char *HeadlessReplayFile(const char *name);
/* The option lines of the replay: how many, and the option at the index, or NULL. The game's command line gets them. */
int HeadlessReplayOptionCount(void);
const char *HeadlessReplayOption(int index);

/* The virtual clock in microseconds, 0 at PlatformStart. */
uint64_t HeadlessMicroseconds(void);

/* Whether --sound was given: the game then finds a Sound Blaster Pro 2, and sound.txt gets what it plays. */
int HeadlessSound(void);
/* A block of size bytes that the card's DAC played, at microseconds per byte, in stereo or mono. */
void HeadlessSoundBlock(const unsigned char *data, int size, int microseconds, int stereo);

#endif
