/* Part p73B5E of the Miles library (AIL 3.01): the library's memory locks, its startup and shutdown, and the driver
 * installer. A driver image is copied to DOS memory, typed as AIL3DIG or AIL3MDI, given a handle and a service timer
 * that calls its function 0x302. MssUninstallDriver undoes that.
 *
 * MssUnlockLibraryMemory (0x740C6) is the row after MssShutdownLibrary (the map's span of that function was split).
 */
#include <stdlib.h>
#include <string.h>

#include "miles/miles.h"

/* Two fields of the driver image that the code reads as one dword. miles.h splits them into two words; the dword at
 * +0x36 is the vector that the install saves (AIL_get_real_vect), and the dword at +0x12 is the real-mode far pointer
 * of the environment variable name. They overlap the next word by design, so they are not second fields. */
#define IMAGE_SAVED_VECTOR(image) (*(unsigned int *)&(image)->savedVectorOffset)
#define IMAGE_NAME_FAR(image) (*(unsigned int *)&(image)->environmentNameOffset)

/* The size of a driver record: 0x28 bytes under Watcom, where pointers are 4 bytes. A host with wider pointers allocates
 * the size of its own struct. */
#define DRIVER_RECORD_SIZE ((int)sizeof(Driver))

/* The library's io block of six dwords, copied as one struct (rep movsd with ecx = 6). */
#define COPY_DRIVER_IO(dst, src) (*(DriverIo *)(dst) = *(DriverIo *)(src))

/* FUNCTION: HST 0x00073B5E */
void MssLockLibraryMemory(void)
{
    if (g_libraryMemoryLocked == 0) {
        MssLockLinearRange(MssLockLibraryMemory, MssUnlockLibraryMemory);
        MssLockMemory(&g_driverHandles, 0x40);
        MssLockMemory(&g_preferences, 0x48);
        MssLockMemory(&g_errorMessage, 0x100);
        MssLockMemory(&g_driverIoUnk, 0x18);
        MssLockMemory(&g_driverTimerBusy, 4);
        MssLockMemory(&g_savedInterruptFlags, 4);
        g_libraryMemoryLocked = 1;
    }
}

/* FUNCTION: HST 0x00073BE7 */
void __cdecl MssDriverTimerCallback(void *user)
{
    if (g_driverTimerBusy == 0) {
        g_driverTimerBusy = 1;
        g_savedInterruptFlags = MssDisableInterrupts();
        AIL_call_driver((Driver *)user, 0x302, 0, 0);
        MssRestoreInterrupts(g_savedInterruptFlags);
        g_driverTimerBusy = 0;
    }
}

/* FUNCTION: HST 0x00073C36 */
int __cdecl MssSetPreference(int number, int value)
{
    int previous;

    previous = g_preferences[number];
    g_preferences[number] = value;
    return previous;
}

/* FUNCTION: HST 0x00073C4F */
Driver *__cdecl MssInstallDriver(void *driverImage, unsigned int driverSize)
{
    Driver *driver;
    unsigned int i;

    driver = MssAllocLockedMemory(DRIVER_RECORD_SIZE);
    if (driver == NULL) {
        strcpy(g_errorMessage, "Insufficient memory for driver descriptor\n");
        return NULL;
    }
    if (MssAllocDosMemory((driverSize + 0xf) >> 4, &driver->linear, &driver->farPointer, &driver->selector) == 0) {
        strcpy(g_errorMessage, "Insufficient low memory\n");
        MssFreeLockedMemory(driver, DRIVER_RECORD_SIZE);
        return NULL;
    }
    memmove(driver->linear, driverImage, driverSize);
    driver->image = driver->linear;
    if (strnicmp(driver->image->typeTag, "AIL3DIG", 7) == 0) {
        driver->driverType = 0;
    } else if (strnicmp(driver->image->typeTag, "AIL3MDI", 7) == 0) {
        driver->driverType = 1;
    } else {
        strcpy(g_errorMessage, "Invalid driver type\n");
        MssFreeDosMemory(driver->linear, driver->farPointer, driver->selector);
        MssFreeLockedMemory(driver, DRIVER_RECORD_SIZE);
        return NULL;
    }
    for (i = 0; i < 16; i++) {
        if (g_driverHandles[i] == NULL) {
            g_driverHandles[i] = driver;
            driver->image->slot = (short)i;
            break;
        }
    }
    if (i == 16) {
        strcpy(g_errorMessage, "Out of driver handles\n");
        MssFreeDosMemory(driver->linear, driver->farPointer, driver->selector);
        MssFreeLockedMemory(driver, DRIVER_RECORD_SIZE);
        return NULL;
    }
    driver->image->unk30 = 0;
    driver->heldUnk = 0;
    driver->savedUnk = -1;
    IMAGE_SAVED_VECTOR(driver->image) = AIL_get_real_vect(0x66);
    AIL_set_real_vect(0x66, driver->image->vector + driver->farPointer);
    driver->shutdown = NULL;
    driver->shutdownArg = NULL;
    AIL_call_driver(driver, 0x300, 0, 0);
    if (driver->image->serviceRate <= 0) {
        driver->timer = MSS_TIMER_NONE;
        return driver;
    }
    driver->timer = AIL_register_timer_ptr(MssDriverTimerCallback);
    if (driver->timer == MSS_TIMER_NONE) {
        strcpy(g_errorMessage, "Out of timer handles\n");
        AIL_set_real_vect(0x66, IMAGE_SAVED_VECTOR(driver->image));
        MssFreeDosMemory(driver->linear, driver->farPointer, driver->selector);
        MssFreeLockedMemory(driver, DRIVER_RECORD_SIZE);
        return NULL;
    }
    AIL_set_timer_user_ptr(driver->timer, driver);
    AIL_set_timer_frequency(driver->timer, driver->image->serviceRate);
    AIL_start_timer(driver->timer);
    return driver;
}

/* FUNCTION: HST 0x00073E7F */
void __cdecl MssUninstallDriver(Driver *driver)
{
    unsigned int i;

    if (driver->shutdown != NULL)
        driver->shutdown(driver->shutdownArg);
    if (driver->timer != MSS_TIMER_NONE)
        AIL_release_timer_handle(driver->timer);
    if (driver->heldUnk != 0) {
        if (driver->savedUnk != -1)
            AIL_restore_USE16_ISR(driver->savedUnk);
        AIL_call_driver(driver, 0x306, 0, 0);
    }
    AIL_set_real_vect(0x66, IMAGE_SAVED_VECTOR(driver->image));
    MssFreeDosMemory(driver->linear, driver->farPointer, driver->selector);
    MssFreeLockedMemory(driver, DRIVER_RECORD_SIZE);
    /* The counter is unsigned, but the test is signed (jl with the entry jump): the original does that. */
    for (i = 0; (int)i < 16; i++) {
        if (driver == g_driverHandles[i])
            g_driverHandles[i] = NULL;
    }
}

/* FUNCTION: HST 0x00073F22 */
int *__cdecl MssGetIoEnvironment(Driver *driver)
{
    unsigned int nameLinear;
    char *value;

    nameLinear = MSS_FAR_LINEAR(IMAGE_NAME_FAR(driver->image));
    if (nameLinear == 0)
        return NULL;
    value = getenv(MSS_DRIVER_LINEAR(driver, nameLinear));
    if (value == NULL)
        return NULL;
    strncpy(driver->image->environmentValue, value, 0x80);
    if (AIL_call_driver(driver, 0x303, 0, 0) == -1)
        return NULL;
    COPY_DRIVER_IO(g_ioEnvironment, driver->image->ioBlock);
    return g_ioEnvironment;
}

/* FUNCTION: HST 0x00073F93 */
void __cdecl MssStartupLibrary(void)
{
    unsigned int i;

    MssLockLibraryMemory();
    AIL_set_preference(0, 200);
    AIL_set_preference(1, 1);
    AIL_set_preference(2, 0x8000);
    AIL_set_preference(3, 100);
    AIL_set_preference(4, 0x10);
    AIL_set_preference(5, 100);
    AIL_set_preference(6, 0x28f);
    AIL_set_preference(7, 0);
    AIL_set_preference(8, 0);
    AIL_set_preference(9, 1);
    AIL_set_preference(10, 0x78);
    AIL_set_preference(11, 8);
    AIL_set_preference(12, 0x7f);
    AIL_set_preference(13, 1);
    AIL_set_preference(14, 0);
    AIL_set_preference(15, 2);
    AIL_set_preference(16, 1);
    AIL_set_preference(17, 1);
    /* The test is signed, as in MssUninstallDriver: the plain unsigned compare gives other bytes (Watcom 10.0). */
    for (i = 0; (int)i < 16; i++)
        g_driverHandles[i] = NULL;
    g_errorMessage[0] = 0;
    MssInstallTimerInterrupt();
}

/* FUNCTION: HST 0x00074099 */
void __cdecl MssShutdownLibrary(void)
{
    int i;
    Driver *driver;

    for (i = 15; i >= 0; i--) {
        driver = g_driverHandles[i];
        if (driver != NULL)
            AIL_uninstall_driver(driver);
    }
    AIL_release_all_timers();
    MssRestoreTimerVector();
}

/* FUNCTION: HST 0x000740C6 */
void MssUnlockLibraryMemory(void)
{
    if (g_libraryMemoryLocked != 0) {
        MssUnlockLinearRange(MssLockLibraryMemory, MssUnlockLibraryMemory);
        MssUnlockMemory(&g_driverHandles, 0x40);
        MssUnlockMemory(&g_preferences, 0x48);
        MssUnlockMemory(&g_errorMessage, 0x100);
        MssUnlockMemory(&g_driverIoUnk, 0x18);
        MssUnlockMemory(&g_driverTimerBusy, 4);
        MssUnlockMemory(&g_savedInterruptFlags, 4);
        g_libraryMemoryLocked = 0;
    }
}
