#include "ctx.h"

s32 ZakoAI_Type0A_Clamp_8013D968(s32 *p, s32 hi, s32 lo) {
    s32 value = *p;

    if (value < lo) {
        *p = lo;
        return 0;
    }

    if (hi < value) {
        *p = hi;
        return 0;
    }

    return 1;
}
