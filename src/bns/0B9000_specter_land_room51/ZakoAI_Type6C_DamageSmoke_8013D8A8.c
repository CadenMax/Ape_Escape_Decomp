#include "ctx.h"
#include "zako.h"

extern unsigned short D_800AE9D0_rand1, D_800AE9D2_rand2;
extern int func_8002FC40(int);
extern int func_8002FB70(int);
extern void Effect_SpawnSmoke_8006D5A8(SVECTOR *);

void ZakoAI_Type6C_DamageSmoke_8013D8A8(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((func_8002FC40(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 9) - 200;
    position.vz = actor->posZ + ((func_8002FB70(angle) * 256) >> 12);
    Effect_SpawnSmoke_8006D5A8(&position);
}
