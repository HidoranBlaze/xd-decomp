#ifndef _UTIL_H_
#define _UTIL_H_

#include <GSAPI/GSsysdolphin_baselib/platform.h>

#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <GSAPI/GSsysdolphin_baselib/baselib/mtx.h>

/// functions
void HSD_MulColor(GXColor* arg0, GXColor* arg1, GXColor* dest);
u32 HSD_GetNbBits(u32 arg0);
s32 HSD_Index2PosNrmMtx(u32 arg0);

#define DEG_TO_RAD_CALC 0.017453292519943295
#define RAD_TO_DEG_CALC 57.29577951308232

static inline float acosf_clamp(float x)
{
    if (x >= 1)
    {
        return 0;
    } else if (x <= -1)
    {
        return M_PI_F;
    } else {
        return acosf(x);
    }
}

static inline float asinf_clamp(float x)
{
    if (x >= 1)
    {
        return M_PI_2_F;
    } else if (x <= -1)
    {
        return -M_PI_2_F;
    } else {
        return asinf(x);
    }
}

static inline float atan2f_check(float y, float x)
{
    if (x == 0.0F) {
        return y >= 0 ? M_PI_2_F : -M_PI_2_F;
    } else {
        return atan2f(y, x);
    }
}

#endif // _UTIL_H_
