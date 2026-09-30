#include "ctx.h"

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

typedef struct Particle {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 unk6;
    s8 unk7;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s8 unkE;
    u8 unkF;
} Particle;

extern Particle D_80144370_chargeStreaks[];
extern u16 D_800AE9D0_rand1;

void TVTower_Boss_StartChargeFX_8013E53C(Entity *arg0, s32 arg1) {
    Vec3s sp0;
    Particle *p;
    s32 i;
    s32 life;

    i = 0x1F;
    p = D_80144370_chargeStreaks;
    life = 0x10;
    for (; i >= 0; i--, p++) {
        p->unk6 = life;
        p->unkF = arg1;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unkE = (D_800AE9D0_rand1 >> 8) & 1;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk7 = (D_800AE9D0_rand1 >> 8) & 0xF;
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk0 = arg0->x + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk2 = arg0->y + (((D_800AE9D0_rand1 >> 8) - 0x80) * 8);
        D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
        p->unk4 = arg0->z - ((D_800AE9D0_rand1 >> 8) * 4);
        sp0.x = arg0->x - p->unk0;
        sp0.y = arg0->y - p->unk2;
        sp0.z = arg0->z - p->unk4;
        p->unk8 = (s16)sp0.x / 16;
        p->unkA = (s16)sp0.y / 16;
        p->unkC = (s16)sp0.z / 16;
    }
}
