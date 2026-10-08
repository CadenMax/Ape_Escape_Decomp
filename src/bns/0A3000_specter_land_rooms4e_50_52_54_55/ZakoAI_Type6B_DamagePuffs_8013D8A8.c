#include "ctx.h"
#include "zako.h"

extern unsigned short D_800AE9D0_rand1, D_800AE9D2_rand2;
extern int rcos(int);
extern int rsin(int);
extern void Effect_SpawnPuff_8006D5A8(SVECTOR *);

// One puff per call (DamageEffects calls it once or twice).
void ZakoAI_Type6B_DamagePuffs_8013D8A8(Zako *actor)
{
    int angle;
    SVECTOR position;
    angle = (actor->heading + (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) * 4096) / 510 + 3072) % 4096;
    position.vx = actor->posX + ((rcos(angle) * 256) >> 12);
    position.vy = actor->posY - ((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 9) - 200;
    position.vz = actor->posZ + ((rsin(angle) * 256) >> 12);
    Effect_SpawnPuff_8006D5A8(&position);
}
