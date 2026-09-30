#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
} Unk12;

typedef struct {
    u8 pad0[0x54];
} Unk84;

extern Unk12 D_8013FC68_bonePoint2[];
extern Unk84 D_8013F998_emitterRings[];

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Effect_SpawnRings_800702E4(SVECTOR *, Unk84 *, s32, s32, SVECTOR *);

void ZakoAI_Type6C_Emitters_8013E2B0(Zako *arg0, s32 idx) {
    SVECTOR sp18;
    SVECTOR sp20;
    Unk84 *ptr;
    Unk12 *a;
    Unk12 *b;
    Unk12 *c;
    s32 dx, dz;

    if (((arg0->flags.w >> 2) & 1) == 0) {
        a = &D_8013FC68_bonePoint2[0];
        b = &D_8013FC68_bonePoint2[1];
        c = &D_8013FC68_bonePoint2[2];
        sp18.vx = c->x - b->x;
        sp18.vy = c->y - b->y;
        sp18.vz = c->z - b->z;
        func_80030200(&sp18, &sp18);

        ptr = &D_8013F998_emitterRings[idx];
        dx = -((arg0->dir.vz * 75) >> 11);
        dz = (arg0->dir.vx * 75) >> 11;
        sp20.vx = (a->x + b->x) / 2 + dx;
        sp20.vy = (a->y + b->y) / 2;
        sp20.vz = (a->z + b->z) / 2 + dz;
        Effect_SpawnRings_800702E4(&sp20, ptr, 1, 0, &sp18);
        sp20.vx = (a->x + b->x) / 2 - dx;
        sp20.vz = (a->z + b->z) / 2 - dz;
        Effect_SpawnRings_800702E4(&sp20, ptr, 1, 0, &sp18);
    }
}
