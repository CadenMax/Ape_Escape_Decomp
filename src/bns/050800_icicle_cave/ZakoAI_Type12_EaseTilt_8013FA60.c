#include "ctx.h"

void ZakoAI_Type12_EaseTilt_8013FA60(s16 *tilt, s32 limit) {
    s32 val;
    s32 sval;
    u16 uval;

    val = *tilt;
    uval = *(volatile u16 *) tilt;
    if (val > 0) {
        uval -= 5;
        *tilt = uval;
        sval = (s16) uval;
        if (sval > limit) {
            *tilt = limit;
        }
    } else if (val < 0) {
        uval += 5;
        *tilt = uval;
        sval = (s16) uval;
        limit = -limit;
        if (sval < limit) {
            *tilt = limit;
        }
    }
}
