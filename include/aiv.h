#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#include <gctypes.h>

// Detection result flags
#define AIV_RESULT_REAL_HARDWARE    0
#define AIV_RESULT_DOLPHIN          (1 << 0)
#define AIV_RESULT_VIRTUAL_WII      (1 << 1)

// Dolphin ioctl command numbers (via /dev/dolphin)
#define DOLPHIN_IOCTL_GET_SYSTEM_TIME  0x01
#define DOLPHIN_IOCTL_GET_VERSION      0x02
#define DOLPHIN_IOCTL_GET_SPEED_LIMIT  0x03
#define DOLPHIN_IOCTL_SET_SPEED_LIMIT  0x04

/**
 * Detect if running under the Dolphin emulator by trying to open
 * the /dev/dolphin IOS device, which only exists in Dolphin.
 *
 * @return true if running under Dolphin, false on real hardware.
 */
bool AIV_IsDolphin(void);

/**
 * Detect if running in vWii mode on Wii U by checking for the
 * vWii-specific system title (title type 0x00010002, id 0x48414741).
 *
 * @return true if running in vWii mode on Wii U, false otherwise.
 */
bool AIV_IsVirtualWii(void);

/**
 * Combined check: returns true if running in any virtual/emulated
 * environment (Dolphin or vWii).
 *
 * @return true if emulated/virtual, false on real Wii hardware.
 */
bool AIV_IsEmulated(void);

/**
 * Returns a bitmask of AIV_RESULT_* flags describing the environment.
 * Combines all detection methods to give a complete picture.
 *
 * @return Bitmask of AIV_RESULT_* values.
 */
u32 AIV_Detect(void);

/**
 * Retrieve the Dolphin emulator version string via /dev/dolphin.
 * Only valid when AIV_IsDolphin() returns true.
 *
 * @param buf      Output buffer for the null-terminated version string.
 * @param buf_size Size of the output buffer in bytes.
 * @return         true on success, false if not running under Dolphin.
 */
bool AIV_GetDolphinVersion(char *buf, u32 buf_size);

/**
 * Retrieve the real host system time in milliseconds from Dolphin.
 * This is the actual PC wall-clock time, not the emulated Wii clock.
 * Useful for detecting emulation slowdowns in time-sensitive applications.
 *
 * @return Real host system time in ms, or 0 if not running under Dolphin.
 */
u64 AIV_GetDolphinSystemTime(void);

#ifdef __cplusplus
}
#endif
