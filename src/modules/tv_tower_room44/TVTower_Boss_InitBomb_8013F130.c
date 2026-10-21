#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossBomb D_80144598_bomb[];
extern void TVTower_BindActorModel_8013D1F0(s32, TVBossBomb *, TVBossAnimRange **);

void TVTower_Boss_InitBomb_8013F130(void) {
    s32 i;
    TVBossBomb *e;

    i = 0;
    e = D_80144598_bomb;

    while (i < 1) {
        TVTower_BindActorModel_8013D1F0(3, e, &e->anims);
        e->state = 0;
        i++;
        e++;
    }
}
