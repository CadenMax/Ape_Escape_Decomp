#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossActor D_80143D70_bossActors[2];
extern s32 TVTower_DrawActorModel_8013E9C8(TVBossActor *, VECTOR *, s32, s32);

void TVTower_Boss_Draw_8013EBC8(void) {
    VECTOR scale;
    TVBossActor *e;
    TVBossActor *e2;
    s32 flags;
    s32 t;

    e = &D_80143D70_bossActors[0];
    e2 = &D_80143D70_bossActors[1];

    if (e->hidden != 0) {
        return;
    }

    scale.vx = 0x1000;
    scale.vy = 0x1000;
    scale.vz = 0x1000;
    flags = 0;

    if (e->hp == 2) {
        t = e->frameCount & 0xF;
        if (t >= 8) {
            t = 0xF - t;
        }

        flags = (t << 4) | 0x10000;
    } else if (e->hp < 2) {
        t = e->frameCount & 7;
        if (t >= 4) {
            t = 7 - t;
        }

        flags = (t << 5) | 0x10000;
    }

    TVTower_DrawActorModel_8013E9C8(e, &scale, flags, 1);

    e2->posY = -0x1080;
    e2->posX = e->posX;
    e2->posZ = e->posZ;
    e2->dir = e->dir;
    scale.vy = 0x1000;
    e2->dir.vy = 0;
    scale.vx = e->posY + 0x1E00;
    scale.vz = scale.vx;
    TVTower_DrawActorModel_8013E9C8(e2, &scale, 0, 0);
}
