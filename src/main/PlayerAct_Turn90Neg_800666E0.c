#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player action 33: turns dir 90 degrees (-z, 0, x).
void PlayerAct_Turn90Neg_800666E0(void) {
    s32 dx;
    s32 dz;

    dz = D_800EC2A0_player.dir.vz;
    dx = D_800EC2A0_player.dir.vx;
    D_800EC2A0_player.dir.vy = 0;
    D_800EC2A0_player.dir.vx = (s16) -dz;
    D_800EC2A0_player.dir.vz = dx;
}
