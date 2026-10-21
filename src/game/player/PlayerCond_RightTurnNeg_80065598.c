#include "ctx.h"
#include "pad.h"

extern Pad D_800E53E0_pad;

s32 PlayerCond_RightTurnNeg_80065598(void) {
    s32 i;
    s32 j;

    if (*(s32 *)0x1F800080 != 0) {
        return 0;
    }

    for (i = 0; i < 10; i++) {
        j = i - 40;
        if (D_800E53E0_pad.rightGesture[(u32)(D_800E53E0_pad.head - j) % 40] == 0x20) {
            return 1;
        }
    }

    return 0;
}
