#include "ctx.h"
#include "zako.h"

void ZakoAI_Type30_FollowParent_8013FF44(Zako *destination, Zako *source)
{
    SVECTOR *position = (SVECTOR *)source->attach0;

    destination->posX = position->vx;
    destination->posY = position->vy;
    destination->posZ = position->vz;
    destination->dir = source->dir;
    destination->heading = source->heading;
}
