#include "ctx.h"
#include "tvtowerboss.h"

void TVTower_Boss_StepToTarget_801407FC(TVBossActor *e, s32 sx, s32 sy, s32 sz) {
    u16 *p = (u16 *)0x1F800000;

    if (e->target.vx - e->posX >= 0 ? e->target.vx - e->posX < sx : e->posX - e->target.vx < sx) {
        e->posX = e->target.vx;
    } else {
        e->posX = e->posX + (((s16)p[4] * sx) >> 12);
    }

    if (e->target.vy - e->posY >= 0 ? e->target.vy - e->posY < sy : e->posY - e->target.vy < sy) {
        e->posY = e->target.vy;
    } else {
        e->posY = e->posY + (((s16)p[9] * sy) >> 12);
    }

    if (e->target.vz - e->posZ >= 0 ? e->target.vz - e->posZ < sz : e->posZ - e->target.vz < sz) {
        e->posZ = e->target.vz;
    } else {
        e->posZ = e->posZ + (((s16)p[6] * sz) >> 12);
    }
}
