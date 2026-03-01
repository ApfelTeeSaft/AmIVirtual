#include "aiv.h"

#include <string.h>
#include <gccore.h>
#include <ogc/es.h>
#include <ogc/ios.h>
#include <ogc/ipc.h>

// vWii-only Wii U Menu channel (HCVA)
// Present only inside Wii U's vWii environment
#define VWII_TITLE_ID UINT64_C(0x0001000248435641)

// Minimum number of system titles expected on a real Wii NAND.
// Real hardware ships with IOS versions and system channels.
// Dolphin by default has very few or no installed titles.
#define MIN_REAL_TITLES 5

bool AIV_IsDolphin(void)
{
    s32 fd = IOS_Open("/dev/dolphin", 0);
    if (fd >= 0) {
        IOS_Close(fd);
        return true;
    }
    return false;
}

bool AIV_IsVirtualWii(void)
{
    u32 title_count = 0;
    if (ES_GetNumTitles(&title_count) < 0)
        return false;

    if (title_count == 0)
        return false;

    u64 *titles = (u64 *)memalign(32, title_count * sizeof(u64));
    if (!titles)
        return false;

    bool found = false;
    if (ES_GetTitles(titles, title_count) >= 0) {
        for (u32 i = 0; i < title_count; i++) {
            if (titles[i] == VWII_TITLE_ID) {
                found = true;
                break;
            }
        }
    }

    free(titles);
    return found;
}

bool AIV_IsEmulated(void)
{
    return AIV_IsDolphin() || AIV_IsVirtualWii();
}

u32 AIV_Detect(void)
{
    u32 result = AIV_RESULT_REAL_HARDWARE;

    if (AIV_IsDolphin())
        result |= AIV_RESULT_DOLPHIN;

    if (AIV_IsVirtualWii())
        result |= AIV_RESULT_VIRTUAL_WII;

    return result;
}

bool AIV_GetDolphinVersion(char *buf, u32 buf_size)
{
    static char out_buf[64] ATTRIBUTE_ALIGN(32);

    s32 fd = IOS_Open("/dev/dolphin", 0);
    if (fd < 0)
        return false;

    memset(out_buf, 0, sizeof(out_buf));

    s32 ret = IOS_Ioctl(fd,
                        DOLPHIN_IOCTL_GET_VERSION,
                        NULL, 0,
                        out_buf, sizeof(out_buf));

    IOS_Close(fd);

    if (ret >= 0) {
        strncpy(buf, out_buf, buf_size - 1);
        buf[buf_size - 1] = '\0';
        return true;
    }
    return false;
}

u64 AIV_GetDolphinSystemTime(void)
{
    static u64 sys_time ATTRIBUTE_ALIGN(32);

    s32 fd = IOS_Open("/dev/dolphin", 0);
    if (fd < 0)
        return 0;

    sys_time = 0;

    IOS_Ioctl(fd,
              DOLPHIN_IOCTL_GET_SYSTEM_TIME,
              NULL, 0,
              &sys_time, sizeof(sys_time));

    IOS_Close(fd);
    return sys_time;
}
