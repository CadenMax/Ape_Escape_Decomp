#include "ctx.h"
#include "zako.h"

void ZakoAI_Type4F_PlaceAtThrower_8013E934(Zako *z, Zako *thrower) {
    SVECTOR *hand = (SVECTOR *)thrower->attach0;
    z->posX = hand->vx - (-(thrower->dir.vz * 40) >> 12);
    z->posY = hand->vy;
    z->posZ = hand->vz + (-(thrower->dir.vx * 40) >> 12);
}
