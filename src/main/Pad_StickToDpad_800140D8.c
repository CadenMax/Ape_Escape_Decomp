#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;

s32 Pad_StickToDpad_800140D8(s32 arg0) {
    s8 *p;
    s8 temp0;
    s8 temp1;

    p = (s8 *) &D_800E53E0_pad + (D_800E53E0_pad.head * 4);
    temp0 = p[2];
    if (temp0 >= 0x61) {
        arg0 |= 0x2000;
    }
    if (temp0 < -0x60) {
        arg0 |= 0x8000;
    }
    temp1 = p[3];
    if (temp1 >= 0x61) {
        arg0 |= 0x1000;
    }
    if (temp1 < -0x60) {
        arg0 |= 0x4000;
    }
    return arg0;
}
