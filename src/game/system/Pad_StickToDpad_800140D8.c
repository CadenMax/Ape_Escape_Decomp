#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;

s32 Pad_StickToDpad_800140D8(s32 buttons) {
    s8 *p;
    s8 stickX;
    s8 stickY;

    p = (s8 *) &D_800E53E0_pad + (D_800E53E0_pad.head * 4);
    stickX = p[2];
    if (stickX >= 0x61) {
        buttons |= 0x2000;
    }

    if (stickX < -0x60) {
        buttons |= 0x8000;
    }

    stickY = p[3];
    if (stickY >= 0x61) {
        buttons |= 0x1000;
    }

    if (stickY < -0x60) {
        buttons |= 0x4000;
    }

    return buttons;
}
