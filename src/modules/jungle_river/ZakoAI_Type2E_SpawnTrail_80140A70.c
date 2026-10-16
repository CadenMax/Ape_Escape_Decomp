#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_Spawn_80069918(s32, SVECTOR *);

// Update calls this with z alone, so the divisor arg1 is whatever a1 holds at the call
void ZakoAI_Type2E_SpawnTrail_80140A70(Zako *z, s32 arg1) {
    SVECTOR pos;
    s32 dx;
    s32 dz;

    dx = ((z->dir.vx * 25) >> 9) / arg1;
    dz = ((z->dir.vz * 25) >> 9) / arg1;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos.vx = z->posX - dx + ((s32) ((D_800AE9D0_rand1 >> 8) - 0x80) / 2);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos.vy = z->posY - (D_800AE9D0_rand1 >> 8);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    pos.vz = z->posZ - dz + ((s32) ((D_800AE9D0_rand1 >> 8) - 0x80) / 2);
    Effect_Spawn_80069918(5, &pos);
}
