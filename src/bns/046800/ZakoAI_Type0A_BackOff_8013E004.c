#include "ctx.h"
#include "zako.h"

void ZakoAI_Type0A_BackOff_8013E004(Zako *actor)
{
    int speed;
    int x;
    int z;

    if (actor->unkA8 != 0)
        actor->unkA8 -= 20;
    speed = (actor->unkA8 >> 3) + 33;
    x = actor->dir.vx * speed;
    z = actor->dir.vz * speed;
    actor->posX -= x >> 12;
    actor->posZ -= z >> 12;
}
