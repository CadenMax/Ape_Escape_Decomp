#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

s32 PlayerCond_Stopped_80065C10(void) {
    s32 var_a0;

    var_a0 = 0;
    if (((u32) (D_800EC2A0_player.moveX + 4) < 9U) && ((u32) (D_800EC2A0_player.moveZ + 4) < 9U) &&
        ((u32) (u16) (D_800EC2A0_player.unk106 + 0xFF) < 0x1FFU)) {
        var_a0 = (u32) (u16) (D_800EC2A0_player.unk104 + 0xFF) < 0x1FFU;
    }
    return var_a0;
}
