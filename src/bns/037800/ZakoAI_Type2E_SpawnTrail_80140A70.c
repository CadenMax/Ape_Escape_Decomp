#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type2E_SpawnTrail_80140A70(Zako *arg0, s32 arg1) {
    SVECTOR sp10;
    s32 dx;
    s32 dz;

    dx = ((arg0->dir.vx * 25) >> 9) / arg1;
    dz = ((arg0->dir.vz * 25) >> 9) / arg1;

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp10.vx = arg0->posX - dx + ((s32) ((D_800AE9D0_rand1 >> 8) - 0x80) / 2);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp10.vy = arg0->posY - (D_800AE9D0_rand1 >> 8);
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp10.vz = arg0->posZ - dz + ((s32) ((D_800AE9D0_rand1 >> 8) - 0x80) / 2);
    Effect_Spawn_80069918(5, &sp10);
}
