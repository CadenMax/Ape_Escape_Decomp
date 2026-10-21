#include "ctx.h"
#include "pad.h"


extern Pad D_800E53E0_pad;
extern u16 D_80136E30_timer;

s32 GameOver_CheckExit_80136724(void) {
    u16 temp;

    if (D_800E53E0_pad.held & D_800E53E0_pad.changed & 0x800) {
        return -1;
    }

    temp = D_80136E30_timer + 1;
    D_80136E30_timer = temp;

    if ((s16) temp >= 0x259) {
        return -1;
    }

    return 0;
}
