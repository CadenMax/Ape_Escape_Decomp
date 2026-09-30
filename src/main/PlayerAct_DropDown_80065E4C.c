#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 D_800EC0E4_jump4;

// Stops horizontal motion and sets vertical velocity to jump4.
void PlayerAct_DropDown_80065E4C(void) {
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.velY = D_800EC0E4_jump4 << 7;
}
