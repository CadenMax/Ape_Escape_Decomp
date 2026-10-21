#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player condition 24: the floor (player +0x12C) is more than 0x40 below Spike and
// moveY +0x34 >= 0x11; ground states 0-5, 7 and 0x2C (and the Dash Hoop dash 0x8D) go to the falling state 0x24 on it.
s32 PlayerCond_Falling_800654D4(void) {
    s32 ret;

    ret = 0;

    if ((D_800EC2A0_player.posY + 0x40) < D_800EC2A0_player.groundY) {
        ret = (D_800EC2A0_player.moveY < 0x11) ^ 1;
    }

    return ret;
}
