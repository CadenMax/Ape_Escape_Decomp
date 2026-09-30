#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 func_800657F0(void) {
    s32 ret;

    ret = 0;
    if (*(u16 *)0x1F80005C == 0) {
        s32 dist;

        dist = (D_800EC2A0_player.moveX * D_800EC2A0_player.moveX) + (D_800EC2A0_player.moveZ * D_800EC2A0_player.moveZ);
        ret = dist > 0x400;
    }
    return ret;
}
