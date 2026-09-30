#include "ctx.h"
#include "zako.h"

extern unsigned short D_800AE9D0_rand1;
extern int func_8002FC40(int);
extern int func_8002FB70(int);

void ZakoAI_Type2C_RandomizeFacing_8013F010(Zako *actor)
{
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    actor->heading = (((D_800AE9D0_rand1 >> 8) * 4096) / 255) % 4096;
    actor->dir.vx = func_8002FC40(actor->heading);
    actor->dir.vz = func_8002FB70(actor->heading);
    actor->animFrame = actor->animTable[actor->anim * 2] +
        (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) *
         (actor->animTable[actor->anim * 2 + 1] - actor->animTable[actor->anim * 2])) / 255;
}
