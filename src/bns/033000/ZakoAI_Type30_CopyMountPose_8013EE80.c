#include "ctx.h"
#include "zako.h"

void ZakoAI_Type30_CopyMountPose_8013EE80(Zako *destination, Zako *source)
{
    destination->posX = source->posX;
    destination->posY = source->posY;
    destination->posZ = source->posZ;
    destination->dir = source->dir;
    destination->heading = source->heading;
}
