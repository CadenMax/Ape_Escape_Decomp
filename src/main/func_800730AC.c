#include "ctx.h"

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
} Obj;

typedef struct {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
    Obj *unkC;
} Ent;

typedef struct {
    s32 vx, vy, vz, pad;
    s32 unk10;
} Pos;

typedef struct {
    u8 pad0[0x12];
    u16 unk12;
    u8 pad14[4];
    u16 unk18;
    u8 pad1A[0x32 - 0x1A];
    s16 unk32;
    u8 pad34[4];
} Thing;

typedef struct {
    u8 pad0[0x8214];
    Thing *unk8214;
    u8 pad8218[0x828C - 0x8218];
    s16 unk828C;
    u8 pad828E[0x82B0 - 0x828E];
    s32 unk82B0;
    s32 unk82B4;
} Game;

extern Ent *D_800B2190;
extern u8 *D_800B21A0;
extern Game D_800EC410;
extern Obj *func_8004F708(Ent *);
extern void func_8007343C(s32, s32);
extern s32 func_80073B00(Thing *, Pos *);

s32 func_800730AC(s16 arg0, Pos *arg1) {
    Ent *e;
    s16 i;
    s32 x;
    s16 y;
    s32 z;
    s32 k;
    s32 t;
    Obj *o;
    Ent *p;

    D_800B2190[0].x = arg1->vx;
    y = arg1->vy;
    D_800B2190[0].y = y;
    if (arg1->unk10 > 0) {
        D_800B2190[0].y = y + arg1->unk10;
    }
    D_800B2190[0].z = arg1->vz;
    for (i = 1; i < 8; i++) {
        D_800B2190[i].x = D_800B2190[0].x;
        D_800B2190[i].y = D_800B2190[0].y;
        if (i >= 4) {
            D_800B2190[i].y -= 0x200;
        }
        D_800B2190[i].z = D_800B2190[0].z;
    }
    k = ((((arg1->vx + D_800EC410.unk82B0) % 512 - 256) >> 31) & 2) | (((arg1->vz + D_800EC410.unk82B4) % 512 - 256) < 0);
    switch (k) {
    case 0:
        func_8007343C(0x200, 0x200);
        break;
    case 1:
        func_8007343C(0x200, -0x200);
        break;
    case 2:
        func_8007343C(-0x200, 0x200);
        break;
    case 3:
        func_8007343C(-0x200, -0x200);
        break;
    }
    for (i = 7; i >= 0; i--) {
        o = func_8004F708(&D_800B2190[i]);
        D_800B2190[i].unkC = o;
        if (o != 0) {
            D_800B2190[i].unk6 = o->unk6;
            D_800B2190[i].unk8 = o->unk8;
            D_800B2190[i].unkA = o->unkA;
            t = o->x;
            D_800B2190[i].x = (t << 9) - D_800EC410.unk82B0 + 0x100;
            t = o->y;
            D_800B2190[i].y = -(t << 9);
            t = o->z;
            D_800B2190[i].z = (t << 9) - D_800EC410.unk82B4 + 0x100;
        }
    }
    for (i = D_800EC410.unk828C - 1; i >= 0; i--) {
        D_800B21A0[i] = 0;
        if (D_800EC410.unk8214[i].unk18 & 0x8000) {
            D_800B21A0[i] = 1;
        } else if (D_800EC410.unk8214[i].unk12 != 14) {
            if (arg0 == 1 && D_800EC410.unk8214[i].unk12 == 1) {
                D_800EC410.unk8214[i].unk32 = -1;
            }
            if (func_80073B00(&D_800EC410.unk8214[i], arg1)) {
                D_800B21A0[i] = 1;
            }
        }
    }
    return 0;
}
