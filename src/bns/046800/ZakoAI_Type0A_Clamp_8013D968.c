#include "ctx.h"

s32 ZakoAI_Type0A_Clamp_8013D968(s32 *arg0, s32 arg1, s32 arg2) {
    s32 value = *arg0;

    if (value < arg2) {
        *arg0 = arg2;
        return 0;
    }
    if (arg1 < value) {
        *arg0 = arg1;
        return 0;
    }
    return 1;
}
