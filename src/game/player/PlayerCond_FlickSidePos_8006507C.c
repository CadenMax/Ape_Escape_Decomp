#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;

s32 PlayerCond_FlickSidePos_8006507C(void) {
    s32 i;
    s32 t;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        t = i - 40;
        if (D_800E53E0_pad.rightGesture[(D_800E53E0_pad.head - t) % 40] == 8) {
            return 1;
        }
    }

    return 0;
}
