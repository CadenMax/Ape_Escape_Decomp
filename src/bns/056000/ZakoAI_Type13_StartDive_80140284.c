#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

void ZakoAI_Type13_StartDive_80140284(Zako *arg0) {
    arg0->state = 3;
    arg0->unkA8 = 0;
    arg0->flags.w |= 0x10000;
    arg0->unkBC = D_800EC2A0_player.posX;
    arg0->unkC0 = D_800EC2A0_player.posZ;
    arg0->unkBE = D_800EC2A0_player.posY - 0xC8;
    arg0->unk8F = 0;
}
