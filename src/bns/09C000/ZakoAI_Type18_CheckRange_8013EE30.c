#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct {
    u8 pad0[8];
    u16 unk8;
} Anim;

extern Player D_800EC2A0_player;

void ZakoAI_Type18_CheckRange_8013EE30(Zako *arg0, Zako *arg1) {
    Player *pl = &D_800EC2A0_player;
    s32 dx, dz, d, near;

    dx = pl->posX - arg0->posX;
    dz = pl->posZ - arg0->posZ;
    d = dx * dx + dz * dz;
    if (d > 0x240000 || arg1->life == 0) {
        arg0->state = 5;
        arg0->unk8F = 0;
        return;
    }
    near = 0x40000;
    if (arg0->state != 6 && d < near) {
        arg0->state = 6;
        arg0->anim = 2;
        arg0->animFrame = ((Anim *)arg0->animTable)->unk8;
        arg0->flags.w &= ~1;
        arg0->flags.w &= ~0x10000;
    }
}

