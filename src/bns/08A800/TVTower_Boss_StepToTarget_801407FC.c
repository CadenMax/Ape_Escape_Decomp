#include "ctx.h"

typedef struct Entity {
    u8 unk00[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 unk30[0x58];
    s16 tx;
    s16 ty;
    s16 tz;
} Entity;

void TVTower_Boss_StepToTarget_801407FC(Entity *e, s32 sx, s32 sy, s32 sz) {
    volatile u16 *p = (volatile u16 *)0x1F800000;

    if (e->tx - e->x >= 0) {
        if (e->tx - e->x < sx) {
            goto set_x;
        }
        goto mul_x;
    }
    if (e->x - e->tx < sx) {
        goto set_x;
    }
    goto mul_x;
set_x:
    e->x = e->tx;
    goto do_y;
mul_x:
    e->x = e->x + (((s16)p[4] * sx) >> 12);
do_y:

    if (e->ty - e->y >= 0) {
        if (e->ty - e->y < sy) {
            goto set_y;
        }
        goto mul_y;
    }
    if (e->y - e->ty < sy) {
        goto set_y;
    }
    goto mul_y;
set_y:
    e->y = e->ty;
    goto do_z;
mul_y:
    e->y = e->y + (((s16)p[9] * sy) >> 12);
do_z:

    if (e->tz - e->z >= 0) {
        if (e->tz - e->z < sz) {
            goto set_z;
        }
        goto mul_z;
    }
    if (e->z - e->tz < sz) {
        goto set_z;
    }
    goto mul_z;
set_z:
    e->z = e->tz;
    return;
mul_z:
    e->z = e->z + (((s16)p[6] * sz) >> 12);
}
