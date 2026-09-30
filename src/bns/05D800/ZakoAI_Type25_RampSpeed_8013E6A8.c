#include "ctx.h"

void ZakoAI_Type25_RampSpeed_8013E6A8(s16 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        if (*arg0 < arg1 * 8) {
            *arg0 += 10;
        }
    } else {
        *arg0 -= 5;
        if (*arg0 < 0) {
            *arg0 = 0;
        }
    }
}
