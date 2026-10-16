#include "ctx.h"
#include "zako.h"

extern unsigned short D_800AE9D0_rand1;
extern int rcos(int);
extern int rsin(int);

void ZakoAI_Type2C_RandomizeFacing_8013F010(Zako *actor)
{
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    actor->heading = (((D_800AE9D0_rand1 >> 8) * 4096) / 255) % 4096;
    actor->dir.vx = rcos(actor->heading);
    actor->dir.vz = rsin(actor->heading);
    actor->animFrame = actor->animTable[actor->anim * 2] +
        (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) *
         (actor->animTable[actor->anim * 2 + 1] - actor->animTable[actor->anim * 2])) / 255;
}
