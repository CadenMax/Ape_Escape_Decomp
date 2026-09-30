#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player condition 57: facing (dir) within about 30 degrees of unk74 (dot >= 0xDDC). Not used by the shared or gadget transition lists.
s32 PlayerCond_FacingTarget_80064D28(void) {
    s32 var_v0;

    var_v0 = ((D_800EC2A0_player.dir.vx * D_800EC2A0_player.targetDir.vx) + (D_800EC2A0_player.dir.vz * D_800EC2A0_player.targetDir.vz)) / 4096;
    return var_v0 >= 0xDDC;
}
