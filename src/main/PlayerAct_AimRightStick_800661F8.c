#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Pad D_800E53E0;
extern Player D_800EC2A0_player;

void PlayerAct_AimRightStick_800661F8(void) {
    if (D_800E53E0.rightMag >= 0x41U) {
        D_800EC2A0_player.targetDir.vy = 0;
        D_800EC2A0_player.targetDir.vx = D_800E53E0.rightWorld.vx;
        D_800EC2A0_player.targetDir.vz = D_800E53E0.rightWorld.vz;
    }
}
