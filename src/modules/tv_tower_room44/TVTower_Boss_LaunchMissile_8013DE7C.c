#include "ctx.h"
#include "tvtowerboss.h"

extern u16 D_800AE9D0_rand1;
extern TVBossMissile D_801442D0_missiles[];

void TVTower_Boss_LaunchMissile_8013DE7C(TVBossMissilePos *src) {
    TVBossMissile *p;
    s32 i;

    for (i = 7; i >= 0; i--) {
        p = &D_801442D0_missiles[i];
        if (p->pos.active == 0) {
            { TVBossMissilePos *d = &D_801442D0_missiles[i].pos; *d = *src; }
            p->pos.active = 1;
            p->pos.timer = 0x10;
            p->state = 0;
            p->shape = 0;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vz = ((D_800AE9D0_rand1 >> 8) - 0x80) * 2;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vy = (D_800AE9D0_rand1 >> 9) + 0x60;
            return;
        }
    }
}
