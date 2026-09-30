#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Pad D_800E53E0;
extern void Player_SetMode_8007B3D4(s32 arg0);

void PlayerAct_ClimbJumpOff_800663B8(void) {
    D_800EC2A0_player.posX -= D_800EC2A0_player.dir.vx / 32;
    D_800EC2A0_player.posZ -= D_800EC2A0_player.dir.vz / 32;
    D_800EC2A0_player.unk120 = -D_800EC2A0_player.dir.vx * 16;
    D_800EC2A0_player.unk128 = -D_800EC2A0_player.dir.vz * 16;
    D_800EC2A0_player.velY = 0xFFFE2000;
    D_800EC2A0_player.unk74 = D_800E53E0.rightWorld;
    D_800EC2A0_player.dir = D_800EC2A0_player.unk74;
    Player_SetMode_8007B3D4(0);
}
