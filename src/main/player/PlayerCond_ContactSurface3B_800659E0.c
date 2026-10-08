#include "ctx.h"

extern u32 D_800EC2F0_playerContact;

// Player condition 47: contact kind 0xA with low byte 0x3B. Not used by the lists in the player data.
// Was PlayerCond_TouchingPole. Tests contact kind 0xA (a room surface) with surface code 0x3B; against room
// 0x02's climbable trunk (shape 0x3B) the contact read 0xA0000000 (surface 0), so 0x3B here is a surface code,
// not that object (in-game check 2026-10-09). Nothing calls it.
s32 PlayerCond_ContactSurface3B_800659E0(void) {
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
