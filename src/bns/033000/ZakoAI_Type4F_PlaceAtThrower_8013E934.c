#include "ctx.h"
#include "zako.h"

void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *arg0, Zako *arg1) {
    SVECTOR *v = (SVECTOR *)arg1->attach0;
    arg0->posX = v->vx - (-(arg1->dir.vz * 40) >> 12);
    arg0->posY = v->vy;
    arg0->posZ = v->vz + (-(arg1->dir.vx * 40) >> 12);
}
