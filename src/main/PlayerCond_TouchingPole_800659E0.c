#include "ctx.h"

extern u32 D_800EC2F0_playerContact;

// Player condition 47: contact kind 0xA with low byte 0x3B. Not used by the lists in the player data.
s32 PlayerCond_TouchingPole_800659E0(void) {
    s32 var_a0;
    u32 var_v0;

    var_a0 = 0;
    if (((u32) D_800EC2F0_playerContact >> 0x1C) == 0xA) {
        var_v0 = D_800EC2F0_playerContact & 0xFF;
        var_v0 = var_v0 ^ 0x3B;
        var_a0 = var_v0 < 1;
    }
    return var_a0;
}
