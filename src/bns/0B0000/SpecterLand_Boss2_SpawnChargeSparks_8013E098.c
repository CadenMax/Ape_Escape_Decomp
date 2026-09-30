#include "ctx.h"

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

typedef struct Particle {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 unk6;
    s8 unk7;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Particle;

extern Particle D_80144FD8_chargeSparks[];
extern u16 D_800AE9D0_rand1;

void SpecterLand_Boss2_SpawnChargeSparks_8013E098(Entity *pos, s16 arg1, s16 arg2) {
    Vec3s delta;
    Particle *p;
    s32 i;
    s32 life;

    i = 0x1F;
    life = 6;
    for (; i >= 0; i--) {
        p = &D_80144FD8_chargeSparks[i];
        p->unk6 = life;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk7 = (D_800AE9D0_rand1 >> 8) & 3;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk0 = pos->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk2 = pos->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk4 = pos->z + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        delta.x = pos->x - p->unk0;
        delta.y = pos->y - p->unk2;
        delta.z = pos->z - p->unk4;
        p->unk8 = (s16) delta.x / 6;
        p->unkA = (s16) delta.y / 6;
        p->unkC = (s16) delta.z / 6;
    }
}
