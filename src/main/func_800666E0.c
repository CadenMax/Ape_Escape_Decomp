#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void func_800666E0(void) {
    s32 temp_a0;
    s32 temp_v1;

    temp_v1 = D_800EC2A0_player.dir.vz;
    temp_a0 = D_800EC2A0_player.dir.vx;
    D_800EC2A0_player.dir.vy = 0;
    D_800EC2A0_player.dir.vx = (s16) -temp_v1;
    D_800EC2A0_player.dir.vz = temp_a0;
}
