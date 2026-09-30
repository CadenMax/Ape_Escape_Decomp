#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern void Player_SetMode_8007B3D4(s32 arg0);

void PlayerAct_SegmentLetGo_80066494(void) {
    Pad *src = &D_800E53E0_pad;

    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.prevVelY = 0;
    D_800EC2A0_player.posY += 0x10;
    D_800EC2A0_player.velX = D_800EC2A0_player.dir.vx * 16;
    D_800EC2A0_player.velZ = D_800EC2A0_player.dir.vz * 16;
    D_800EC2A0_player.targetDir = src->rightWorld;
    D_800EC2A0_player.dir = D_800EC2A0_player.targetDir;
    Player_SetMode_8007B3D4(0);
}
