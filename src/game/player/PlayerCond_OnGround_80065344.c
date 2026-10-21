#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player condition 19: on the ground: floor height (player +0x12C) <= y (+0x28)
// and not in a pit (notInPit, +0x136). Airborne (9) lands to idle (0) on it.
s32 PlayerCond_OnGround_80065344(void) {
    s32 ret;

    ret = 0;

    if (D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
        ret = D_800EC2A0_player.notInPit != 0;
    }

    return ret;
}
