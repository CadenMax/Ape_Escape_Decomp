#include "ctx.h"
#include "player.h"

typedef struct {
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0C;
    s32 jump3;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 jusp2;
} Struct_800EC0D0;

extern Struct_800EC0D0 D_800EC0D0_kakeruParams;
extern Player D_800EC2A0_player;

// Jump variant: vertical velocity = jump3, horizontal scaled by jusp2 percent.
void PlayerAct_JumpJusp2_80065E78(void) {
    D_800EC2A0_player.velY = D_800EC0D0_kakeruParams.jump3 << 7;
    D_800EC2A0_player.prevVelX = (D_800EC2A0_player.prevVelX * D_800EC0D0_kakeruParams.jusp2) / 100;
    D_800EC2A0_player.prevVelZ = (D_800EC2A0_player.prevVelZ * D_800EC0D0_kakeruParams.jusp2) / 100;
}
