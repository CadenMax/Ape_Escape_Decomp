#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
} Unk12;

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x7A];
    u32 unkE0;
} Unk8013E2B0;

typedef struct {
    u8 pad0[0x54];
} Unk84;

extern Unk12 D_8013FC68[];
extern Unk84 D_8013F998[];

extern void func_80030200(SVECTOR *, SVECTOR *);
extern void func_800702E4(SVECTOR *, Unk84 *, s32, s32, SVECTOR *);

void func_8013E2B0(Unk8013E2B0 *arg0, s32 idx) {
    SVECTOR sp18;
    SVECTOR sp20;
    Unk84 *ptr;
    Unk12 *a;
    Unk12 *b;
    Unk12 *c;
    s32 dx, dz;

    if (((arg0->unkE0 >> 2) & 1) == 0) {
        a = &D_8013FC68[0];
        b = &D_8013FC68[1];
        c = &D_8013FC68[2];
        sp18.vx = c->x - b->x;
        sp18.vy = c->y - b->y;
        sp18.vz = c->z - b->z;
        func_80030200(&sp18, &sp18);

        ptr = &D_8013F998[idx];
        dx = -((arg0->unk64 * 75) >> 11);
        dz = (arg0->unk60 * 75) >> 11;
        sp20.vx = (a->x + b->x) / 2 + dx;
        sp20.vy = (a->y + b->y) / 2;
        sp20.vz = (a->z + b->z) / 2 + dz;
        func_800702E4(&sp20, ptr, 1, 0, &sp18);
        sp20.vx = (a->x + b->x) / 2 - dx;
        sp20.vz = (a->z + b->z) / 2 - dz;
        func_800702E4(&sp20, ptr, 1, 0, &sp18);
    }
}
