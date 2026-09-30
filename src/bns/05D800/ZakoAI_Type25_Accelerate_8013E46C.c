#include "ctx.h"

extern s32 ZakoAI_Type25_ClampMag_8013E43C(s32, s32);

void ZakoAI_Type25_Accelerate_8013E46C(s16 *arg0, s16 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 v;

    *arg0 = v = *arg0 + ZakoAI_Type25_ClampMag_8013E43C(arg2, arg4);
    if (v > arg3) {
        *arg0 = arg3;
    } else if (v < -arg3) {
        *arg0 = -arg3;
    }
    *arg1 = *arg0;
    if (*arg0 < 0) {
        *arg0 = *arg0 + 1;
    } else if (*arg0 > 0) {
        *arg0 = *arg0 - 1;
    }
}
