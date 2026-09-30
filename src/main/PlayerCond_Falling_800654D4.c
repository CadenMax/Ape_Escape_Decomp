#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player condition 24: the floor (player +0x12C) is more than 0x40 below Spike and
// +0x34 >= 0x11; many ground states go to state 36 on it (walking off a ledge).
s32 PlayerCond_Falling_800654D4(void) {
    s32 var_a1;

    var_a1 = 0;
    if ((D_800EC2A0_player.posY + 0x40) < D_800EC2A0_player.groundY) {
        var_a1 = (D_800EC2A0_player.moveY < 0x11) ^ 1;
    }
    return var_a1;
}
