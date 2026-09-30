#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void PlayerAct_AimRightStick_800661F8(void);

void PlayerAct_LedgeLetGo_8006633C(void) {
    D_800EC2A0_player.posX -= D_800EC2A0_player.dir.vx / 32;
    D_800EC2A0_player.posZ -= D_800EC2A0_player.dir.vz / 32;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.velY = 0;
    D_800EC2A0_player.posY += 0x100;
    PlayerAct_AimRightStick_800661F8();
}
