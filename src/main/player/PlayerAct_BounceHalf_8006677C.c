#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player action 17: velY = -prevVelY / 2 (a bounce at half speed).
void PlayerAct_BounceHalf_8006677C(void) {
    D_800EC2A0_player.velY = -D_800EC2A0_player.prevVelY / 2;
}
