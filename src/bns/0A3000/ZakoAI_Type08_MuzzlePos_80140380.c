#include "ctx.h"
#include "zako.h"

void ZakoAI_Type08_MuzzlePos_80140380(Zako *arg0, SVECTOR *arg1, s32 arg2) {
    arg1->vx = arg0->posX + ((arg0->dir.vx * arg2) >> 12);
    arg1->vy = (arg0->posY + ((arg0->dir.vy * arg2) >> 12)) - 0x4C;
    arg1->vz = arg0->posZ + ((arg0->dir.vz * arg2) >> 12);
}
