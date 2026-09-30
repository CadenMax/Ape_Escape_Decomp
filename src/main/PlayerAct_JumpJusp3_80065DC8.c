#include "ctx.h"
#include "player.h"

typedef struct {
    char pad0[0x10];
    s32 jump3;
    char pad14[0x1C];
    s32 jusp3;
} UnkC0D0;

extern Player D_800EC2A0_player;
extern UnkC0D0 D_800EC0D0_kakeruParams;

// Jump variant: vertical velocity = jump3, horizontal scaled by jusp3 percent.
void PlayerAct_JumpJusp3_80065DC8(void) {
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.jump3 << 7;
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.prevVelX * D_800EC0D0_kakeruParams.jusp3) / 100;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.prevVelZ * D_800EC0D0_kakeruParams.jusp3) / 100;
}
