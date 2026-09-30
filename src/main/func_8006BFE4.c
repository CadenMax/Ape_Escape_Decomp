#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void func_8006B5D0(s16 a0, s16 a1, s16 a2);

void func_8006BFE4(void) {
    func_8006B5D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
}
