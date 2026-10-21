#include "ctx.h"
#include "player.h"
#include "zako.h"

typedef struct {
    u8 pad0[8];
    u16 anim2Start;                     // animTable[2].start
} Anim;

extern Player D_800EC2A0_player;

void ZakoAI_Type18_CheckRange_8013EE30(Zako *z, Zako *parent) {
    Player *pl = &D_800EC2A0_player;
    s32 dx, dz, d, near;

    dx = pl->posX - z->posX;
    dz = pl->posZ - z->posZ;
    d = dx * dx + dz * dz;
    if (d > 0x240000 || parent->life == 0) {
        z->state = 5;
        z->unk8F = 0;
        return;
    }

    near = 0x40000;
    if (z->state != 6 && d < near) {
        z->state = 6;
        z->anim = 2;
        z->animFrame = ((Anim *)z->animTable)->anim2Start;
        z->flags.w &= ~1;
        z->flags.w &= ~0x10000;
    }
}

