#include "ctx.h"
#include "player.h"

extern KakeruParams D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Jump variant: vertical velocity = jump3, horizontal scaled by jusp2 percent.
void PlayerAct_JumpJusp2_80065E78(void) {
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.jump3 << 7;
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.prevVelX * D_800EC0D0_kakeruParams.jusp2) / 100;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.prevVelZ * D_800EC0D0_kakeruParams.jusp2) / 100;
}
