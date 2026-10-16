#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Pad D_800E53E0_pad;
extern Player D_800EC2A0_player;

// Player action 16: when the newest rightGesture is 0x10 or 0x20 (turning), targetDir = the right stick's world direction.
void PlayerAct_AimOnRightTurn_80066728(void) {
    u16 temp;

    temp = D_800E53E0_pad.rightGesture[D_800E53E0_pad.head];
    if ((temp == 0x10) || (temp == 0x20)) {
        D_800EC2A0_player.targetDir.vy = 0;
        D_800EC2A0_player.targetDir.vx = D_800E53E0_pad.rightWorld.vx;
        D_800EC2A0_player.targetDir.vz = D_800E53E0_pad.rightWorld.vz;
    }
}
