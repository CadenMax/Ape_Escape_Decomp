#include "ctx.h"
#include "specterboss1.h"

extern Boss1Missile D_80140948_missiles[];
extern Boss1Ctl D_801408C0_bossCtl;

void SpecterLand_Boss1_SpawnMissile_8013DE38(s32 unused, SVECTOR *src) {
    Boss1Missile *p;
    s32 i;
    s32 n;

    n = 3;
    p = D_80140948_missiles;
    do {
        if (p->state == 0) {
            p->state = 1;
            p->timer = 1;
            p->target = *src;
            p->target.vy += 0xC0;
            for (i = 0; i < 8; i++) {
                p->trail[i] = D_801408C0_bossCtl.muzzle;
            }
            return;
        }
        p++;
    } while (--n >= 0);
}
