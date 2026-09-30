#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player action 34: turns dir 90 degrees the other way (z, 0, -x).
void PlayerAct_Turn90Pos_80066704(void) {
    s32 a0;
    s32 v1;

    a0 = D_800EC2A0_player.dir.vz;
    v1 = D_800EC2A0_player.dir.vx;
    D_800EC2A0_player.dir.vy = 0;
    D_800EC2A0_player.dir.vx = a0;
    D_800EC2A0_player.dir.vz = -v1;
}
