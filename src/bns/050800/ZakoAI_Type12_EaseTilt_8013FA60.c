#include "ctx.h"

void ZakoAI_Type12_EaseTilt_8013FA60(s16 *arg0, s32 arg1) {
    s32 val;
    s32 sval;
    u16 uval;

    val = *arg0;
    uval = *(volatile u16 *) arg0;
    if (val > 0) {
        uval -= 5;
        *arg0 = uval;
        sval = (s16) uval;
        if (sval > arg1) {
            *arg0 = arg1;
        }
    } else if (val < 0) {
        uval += 5;
        *arg0 = uval;
        sval = (s16) uval;
        arg1 = -arg1;
        if (sval < arg1) {
            *arg0 = arg1;
        }
    }
}
