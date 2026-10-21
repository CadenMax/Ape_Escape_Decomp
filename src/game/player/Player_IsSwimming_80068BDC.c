#include "ctx.h"

extern u16 D_800EC2FE_playerState;

s32 Player_IsSwimming_80068BDC(void) {
    u16 v = D_800EC2FE_playerState;
    if (((u32)(v - 0x46) < 2U) || (v == 0x49) || (v == 0x4A) || (v == 0x4C)) {
        return 1;
    }

    return 0;
}
