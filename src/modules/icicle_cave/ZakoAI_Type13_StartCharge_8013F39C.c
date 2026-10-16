#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;

void ZakoAI_Type13_StartCharge_8013F39C(Zako *z) {
    z->state = 3;
    z->unkA8 = 0;
    z->flags.w |= 0x10000;
    z->unkBC = D_800EC2A0_player.posX;
    z->unkC0 = D_800EC2A0_player.posZ;
    z->unkBE = D_800EC2A0_player.posY - 0xC8;
    z->unk8F = 0;
}
