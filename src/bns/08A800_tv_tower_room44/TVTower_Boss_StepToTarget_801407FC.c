#include "ctx.h"
#include "tvtowerboss.h"

void TVTower_Boss_StepToTarget_801407FC(TVBossActor *e, s32 sx, s32 sy, s32 sz) {
    volatile u16 *p = (volatile u16 *)0x1F800000;

    if (e->target.vx - e->posX >= 0) {
        if (e->target.vx - e->posX < sx) {
            goto set_x;
        }
        goto mul_x;
    }
    if (e->posX - e->target.vx < sx) {
        goto set_x;
    }
    goto mul_x;
set_x:
    e->posX = e->target.vx;
    goto do_y;
mul_x:
    e->posX = e->posX + (((s16)p[4] * sx) >> 12);
do_y:

    if (e->target.vy - e->posY >= 0) {
        if (e->target.vy - e->posY < sy) {
            goto set_y;
        }
        goto mul_y;
    }
    if (e->posY - e->target.vy < sy) {
        goto set_y;
    }
    goto mul_y;
set_y:
    e->posY = e->target.vy;
    goto do_z;
mul_y:
    e->posY = e->posY + (((s16)p[9] * sy) >> 12);
do_z:

    if (e->target.vz - e->posZ >= 0) {
        if (e->target.vz - e->posZ < sz) {
            goto set_z;
        }
        goto mul_z;
    }
    if (e->posZ - e->target.vz < sz) {
        goto set_z;
    }
    goto mul_z;
set_z:
    e->posZ = e->target.vz;
    return;
mul_z:
    e->posZ = e->posZ + (((s16)p[6] * sz) >> 12);
}
