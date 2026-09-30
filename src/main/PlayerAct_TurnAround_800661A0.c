#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void PlayerAct_TurnAround_800661A0(void) {
    D_800EC2A0_player.blendTimer = 0;
    D_800EC2A0_player.dir.vx = (u16) -(s32) D_800EC2A0_player.dir.vx;
    D_800EC2A0_player.dir.vz = (u16) -(s32) D_800EC2A0_player.dir.vz;
}
