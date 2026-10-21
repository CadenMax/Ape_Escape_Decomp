#include "ctx.h"
#include "room56boss.h"

typedef struct Entity {
    u16 x;
    u16 y;
    u16 z;
    s16 unk6;
} Entity;

typedef struct Vec3s {
    u16 x;
    u16 y;
    u16 z;
} Vec3s;

extern Room56BossSpark D_80144FD8_chargeSparks[];
extern u16 D_800AE9D0_rand1;

void SpecterLand_Room56Boss_SpawnChargeSparks_8013E098(Entity *pos, s16 arg1, s16 arg2) {
    Vec3s delta;
    Room56BossSpark *p;
    s32 i;
    s32 life;

    i = 0x1F;
    life = 6;

    for (; i >= 0; i--) {
        p = &D_80144FD8_chargeSparks[i];
        p->life = life;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->delay = (D_800AE9D0_rand1 >> 8) & 3;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->x = pos->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->y = pos->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->z = pos->z + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        delta.x = pos->x - p->x;
        delta.y = pos->y - p->y;
        delta.z = pos->z - p->z;
        p->vx = (s16) delta.x / 6;
        p->vy = (s16) delta.y / 6;
        p->vz = (s16) delta.z / 6;
    }
}
