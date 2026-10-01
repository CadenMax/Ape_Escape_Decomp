#include "ctx.h"

// Player condition 26: R1 or R2 newly pressed. Idle (0) goes to jump take-off
// (8) with PlayerAct_Jump on it (seen in PCSX-Redux).
s32 PlayerCond_JumpPressed_80064B68(void) {
    vu32 *p = (vu32 *)0x1F800000;
    return (p[0x16] & p[0x15]) & 0xA;
}
