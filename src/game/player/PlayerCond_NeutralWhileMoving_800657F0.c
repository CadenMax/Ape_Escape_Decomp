#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player condition 42: left stick neutral while moveX^2 + moveZ^2 > 0x400. No transition list uses it (RAM dump of the animation sets).
s32 PlayerCond_NeutralWhileMoving_800657F0(void) {
    s32 ret;

    ret = 0;

    if (*(u16 *)0x1F80005C == 0) {
        s32 dist;

        dist = (D_800EC2A0_player.moveX * D_800EC2A0_player.moveX) + (D_800EC2A0_player.moveZ * D_800EC2A0_player.moveZ);
        ret = dist > 0x400;
    }

    return ret;
}
