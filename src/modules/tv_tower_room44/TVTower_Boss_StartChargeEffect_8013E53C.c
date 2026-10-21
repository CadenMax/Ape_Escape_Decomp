#include "ctx.h"
#include "tvtowerboss.h"

typedef struct Entity {
    u16 x;
    u16 y;
    u16 z;
} Entity;

typedef struct Vec3s {
    u16 x;
    u16 y;
    u16 z;
} Vec3s;

extern TVBossStreak D_80144370_chargeStreaks[];
extern u16 D_800AE9D0_rand1;

void TVTower_Boss_StartChargeEffect_8013E53C(Entity *pos, s32 color) {
    Vec3s d;
    TVBossStreak *p;
    s32 i;
    s32 life;

    i = 0x1F;
    p = D_80144370_chargeStreaks;
    life = 0x10;

    for (; i >= 0; i--, p++) {
        p->life = life;
        p->color = color;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->asEffect = (D_800AE9D0_rand1 >> 8) & 1;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->delay = (D_800AE9D0_rand1 >> 8) & 0xF;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->x = pos->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->y = pos->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->z = pos->z - ((D_800AE9D0_rand1 >> 8) * 4);
        d.x = pos->x - p->x;
        d.y = pos->y - p->y;
        d.z = pos->z - p->z;
        p->vx = (s16)d.x / 16;
        p->vy = (s16)d.y / 16;
        p->vz = (s16)d.z / 16;
    }
}
