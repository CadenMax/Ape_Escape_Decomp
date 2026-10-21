#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u8 D_800B1D08_ringTemplate1[];
extern void Effect_Spawn_80069918(int, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, u8 *, int, int, SVECTOR *);

void SpecterLand_BurstFlashRings_8013D180(Zako *e, s32 dx, s32 dy, s32 dz) {
    SVECTOR pos;
    SVECTOR rot;
    s32 i;

    pos.vx = e->posX + dx;
    pos.vy = e->posY + dy;
    pos.vz = e->posZ + dz;
    Effect_Spawn_80069918(0x113, &pos);

    for (i = 0; i < 3; i++) {
        rot.vx = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vy = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        rot.vz = ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 4) & 0xFF0;
        Effect_SpawnRings_800702E4(&pos, D_800B1D08_ringTemplate1, 1, i * 2, &rot);
    }
}
