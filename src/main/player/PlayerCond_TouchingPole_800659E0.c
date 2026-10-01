#include "ctx.h"

extern u32 D_800EC2F0_playerContact;

// Player condition 47: contact kind 0xA with low byte 0x3B. Not used by the lists in the player data.
s32 PlayerCond_TouchingPole_800659E0(void) {
    s32 ret;
    u32 sub;

    ret = 0;
    if (((u32) D_800EC2F0_playerContact >> 0x1C) == 0xA) {
        sub = D_800EC2F0_playerContact & 0xFF;
        sub = sub ^ 0x3B;
        ret = sub < 1;
    }
    return ret;
}
