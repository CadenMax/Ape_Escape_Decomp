#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void func_80066148(void) {
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk108 + (D_800EC2A0_player.dir.vx << 5);
    D_800EC2A0_player.unk110 = D_800EC2A0_player.unk110 + (D_800EC2A0_player.dir.vz << 5);
}
