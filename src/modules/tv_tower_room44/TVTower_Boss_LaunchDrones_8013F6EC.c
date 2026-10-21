#include "ctx.h"
#include "tvtowerboss.h"

extern u16 D_800AE9D0_rand1;
extern TVBossDrone D_80143AF0_drones[];

void TVTower_Boss_LaunchDrones_8013F6EC(SVECTOR *pos) {
    TVBossDrone *p;
    s32 i;
    s32 type;

    type = 0;
    p = D_80143AF0_drones;
    for (i = 0; i < 4; i++, p++) {
        p->state = 1;
        p->delay = i * 30;
        p->shape = 0;
        p->pos.vx = pos->vx;
        p->pos.vy = pos->vy;
        p->pos.vz = pos->vz;
        p->bobAngle = 0;
        p->circleAngle = 0;
        p->timer = 0;
        p->vel.pad = 0;
        p->mode = type;
        p->hp = 2;

        switch (type) {
        case 0:
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vx = 0;
            p->vel.vy = ((D_800AE9D0_rand1 >> 8) & 0x3F) - 0x20;
            D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
            p->vel.vy = 0;
            p->vel.vz = -12 - ((D_800AE9D0_rand1 >> 8) & 0xF);
            p->limit = 0xFF;
            break;
        case 1:
            p->limit = 0xF0;
            p->bouncing = 0;
            p->vel.vx = 0;
            p->vel.vy = 7;
            p->vel.vz = -0x18;
            break;
        }

        p->animFrame = 0;
        type = 1;
    }
}
