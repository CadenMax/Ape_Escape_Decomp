#include "ctx.h"

typedef struct P2 {
    s16 x;
    s16 y;
} P2;

typedef struct Trig {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
} Trig;

typedef struct Cam {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Cam;

typedef struct Eff {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct Thing {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x38 - 0x1A];
} Thing;

typedef struct Big {
    u8 pad0[0x8214];
    Thing *unk8214;
} Big;

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Cam D_800EC2A0_player;
extern Big D_800EC410;

extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern s32 func_80046638(s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, void *, s32);
extern s32 func_80093928(s32, Thing *, SVECTOR *);
extern void func_80066F4C(SVECTOR *, s32);

s32 func_800934D8(P2 *a, P2 *b, s16 ang, s32 *out) {
    s32 cc;
    s32 ss;
    s32 cs;
    s32 r;

    cc = func_8002FB70(ang) * func_8002FB70(ang) / 4096;
    ss = func_8002FC40(ang) * func_8002FC40(ang) / 4096;
    cs = func_8002FC40(ang) * func_8002FB70(ang) / 4096;
    out[1] = cs * (a->x - b->x) / 4096 + ss * b->y / 4096 + cc * a->y / 4096;
    out[0] = cs * (a->y - b->y) / 4096 + cc * b->x / 4096 + ss * a->x / 4096;
    r = func_80046638(out[0] - a->x, out[1] - a->y, 0);
    out[2] = func_80046638(out[0] - b->x, out[1] - b->y, 0);
    return r;
}

s32 func_800936D0(Trig *t) {
    Cam *c;
    SVECTOR v;
    Eff *e;
    s16 k;
    s32 d;

    c = &D_800EC2A0_player;
    d = func_80046638(c->unk24 - t->unk8, c->unk28 - t->unkA, c->unk2C - t->unkC);
    if (t->unkE < d) {
        return 0;
    }
    v.vx = c->unk24 - t->unk8;
    v.vy = c->unk28 - t->unkA;
    v.vz = c->unk2C - t->unkC;
    func_80030200(&v, &v);
    switch (t->unk10) {
    case 1:
        k = 0x301;
        break;
    case 2:
        k = 0x401;
        break;
    default:
        k = 0x201;
        break;
    }
    e = func_80072280();
    if (e != 0) {
        e->unk18 = v;
        e->unk0 = t->unk8;
        e->unk4 = t->unkA;
        e->unk8 = t->unkC;
        e->unk20 = t->unkE;
        e->unk24 = k;
        e->unk26 = 0x202;
        Collision_Set_80071EA4(6, e, 0);
    }
    return 0;
}

