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

void SpecterLand_Boss2_SpawnChargeSparks_8013E098(Entity *arg0, s16 arg1, s16 arg2) {
    Vec3s sp0;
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
        p->unk0 = arg0->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk2 = arg0->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk4 = arg0->z + (((D_800AE9D0_rand1 >> 8) - 0x80) * 4);
        sp0.x = arg0->x - p->unk0;
        sp0.y = arg0->y - p->unk2;
        sp0.z = arg0->z - p->unk4;
        p->unk8 = (s16) sp0.x / 6;
        p->unkA = (s16) sp0.y / 6;
        p->unkC = (s16) sp0.z / 6;
    }
}
