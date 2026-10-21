#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 PlayerCond_Stopped_80065C10(void) {
    s32 ret;

    ret = 0;

    if (((u32) (D_800EC2A0_player.moveX + 4) < 9U) && ((u32) (D_800EC2A0_player.moveZ + 4) < 9U) &&
        ((u32) (u16) (D_800EC2A0_player.slopeZ + 0xFF) < 0x1FFU)) {
        ret = (u32) (u16) (D_800EC2A0_player.slopeX + 0xFF) < 0x1FFU;
    }

    return ret;
}
