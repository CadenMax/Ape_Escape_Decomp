#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossDrone D_80143AF0_drones[4];

extern void TVTower_BindActorModel_8013D1F0(s32, void *, void *);

void TVTower_Boss_InitDrones_8013F68C(void) {
    s32 i;
    TVBossDrone *p;

    i = 3;
    p = D_80143AF0_drones;
    do {
        TVTower_BindActorModel_8013D1F0(2, p, &p->anims);
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
