#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossBomb D_80144598_bomb[];
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void TVTower_Boss_DropBomb_8013F1B4(SVECTOR *pos) {
    s32 i;
    TVBossBomb *p;

    p = D_80144598_bomb;

    for (i = 0; i < 1; i++) {
        if (p->state == 0) {
            p->state = 1;
            p->posX = pos->vx;
            p->posY = pos->vy;
            p->posZ = pos->vz;
            p->velX = 0;
            p->velY = 0;
            p->velZ = 0;
            p->timer = 0;
            Effect_Spawn_80069918(0x113, pos);
            return;
        }

        p++;
    }
}
