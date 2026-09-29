#include "ctx.h"

typedef struct Obj {
    u8 pad0[0xE];
    s16 unkE;
    u8 pad10[2];
    u16 unk12;
} Obj;

typedef struct Ent {
    s16 x, y, z;
    s16 unk6, unk8, unkA;
    Obj *unkC;
} Ent;

typedef struct Thing {
    s16 x;
    u16 unk2;
    s16 z;
    s16 unk6;
    u16 unk8;
    u8 padA[0x10 - 0xA];
    u16 unk10;
    u16 unk12;
    u8 pad14[2];
    u16 unk16;
    u8 pad18[0x32 - 0x18];
    u16 unk32;
    u8 pad34[4];
} Thing;

typedef struct Game {
    u8 pad0[0x8214];
    Thing *unk8214;
    u8 pad8218[0x828C - 0x8218];
    u16 unk828C;
} Game;

typedef struct Mover {
    s32 x;
    s32 y;
    s32 z;
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad18[0x20 - 0x18];
    s16 unk20;
    s16 unk22;
    u8 pad24[4];
    u16 unk28;
    u8 pad2A[2];
    u32 unk2C;
} Mover;

typedef struct Res {
    s32 r0;
    s32 r1;
    s32 r2;
    s32 r3;
    s32 r4;
    s32 r5;
} Res;

typedef struct Pos3 {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[2];
    u16 unk28;
    u8 pad2A[2];
    u16 unk2C;
} Pos3;

extern Ent *D_800B2190;
extern s32 *D_800B2194;
extern u8 *D_800B21A0;
extern u16 D_800B21A4;
extern s16 D_800B21A6;
extern s32 (*D_800B21C0[])(Ent *, s32 *, s32 *);
extern s32 (*D_800B21E8[])(Thing *, s32 *, s32 *);
extern Game D_800EC410;
extern Pos3 D_800F5AE0_rcCar;
extern s32 func_80073A5C(s16, s16, s16, s16);
extern void func_8009954C(void);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, void *);
extern int abs(int);

s32 func_800734B0(s32 arg0, Mover *o) {
    s32 *q = (s32 *)0x1F8000F0;
    Res *res = (Res *)0x1F800100;
    s32 *acc = (s32 *)0x1F800118;
    SVECTOR sv;
    u32 flags;
    s16 i;
    s32 maxv;
    Thing *e;
    s32 ret;
    s32 (**fp1)(Ent *, s32 *, s32 *);
    Ent *ent;
    s32 (**fp2)(Thing *, s32 *, s32 *);
    s32 z;
    u16 t12;

    flags = 0;
    maxv = 0;
    z = 0;
    acc[0] = 0;
    o->x += o->vx;
    o->z += o->vz;
    acc[2] = 0;
    acc[1] = 0;
    D_800B21A6 = -0x3E7;
    q[0] = o->unk20;
    q[2] = o->unk22;
    for (i = 0; i < 8; i++) {
        if (D_800B2190[i].unkC == 0) {
            continue;
        }
        D_800B2194[0] = o->x + acc[0];
        { s32 *t = D_800B2194 + 1; *t = o->y + o->vy + acc[1]; }
        D_800B2194[2] = o->z + acc[2];
        q[1] = (s16)D_800B2190[i].unkC->unk12;
        fp1 = (s32 (**)(Ent *, s32 *, s32 *))((u8 *)D_800B21C0 + ((D_800B2190[i].unkC->unk12 & 0xF000) >> 10));
        *(s32 *)res = 0;
        ent = &D_800B2190[i];
        res->r5 = 0;
        res->r4 = 0;
        res->r3 = 0;
        res->r2 = 0;
        res->r1 = 0;
        if ((*fp1)(ent, q, (s32 *)res) == 0) {
            continue;
        }
        if (i == 7) {
            o->vy += res->r3;
            if (res->r3 != 0) {
                goto maxcheck;
            }
        }
        acc[2] += res->r2;
        acc[0] += res->r0;
        flags = D_800B2190[i].unkC->unkE | 0xA0000000;
        continue;
    maxcheck:
        if (maxv < res->r3) {
            maxv = res->r3;
        }
    }
    for (i = D_800EC410.unk828C - 1; i >= 0; i--) {
        D_800B21A6 = i;
        if (D_800B21A0[i] != 0) {
            continue;
        }
        D_800B21A4++;
        D_800B2194[0] = o->x + acc[0];
        { s32 *t = D_800B2194 + 1; *t = o->y + o->vy + acc[1]; }
        D_800B2194[2] = o->z + acc[2];
        q[1] = D_800EC410.unk8214[i].unk10;
        fp2 = (s32 (**)(Thing *, s32 *, s32 *))((u8 *)D_800B21E8 + ((D_800EC410.unk8214[i].unk10 & 0xF000) >> 10));
        res->r0 = 0;
        res->r5 = 0;
        res->r4 = 0;
        res->r3 = 0;
        res->r2 = 0;
        res->r1 = 0;
        if ((*fp2)(&D_800EC410.unk8214[i], q, (s32 *)res) == 0) {
            continue;
        }
        if (z < res->r3 &&
            func_80073A5C(D_800B2194[1], o->unk22, D_800EC410.unk8214[i].unk2 + res->r4, D_800EC410.unk8214[i].unk8 + res->r5)) {
            o->vy += res->r3;
        } else {
            acc[0] += res->r0;
            acc[2] += res->r2;
        }
        e = (Thing *)(i * 56 + (s32)D_800EC410.unk8214);
        t12 = e->unk12;
        flags = e->unk16 | 0xA0000000;
        if ((u8)t12 == 1) {
            flags |= 0x08000000;
        }
        if (t12 == 1) {
            e->unk32 = o->unk28;
            o->unk2C = flags | 0xA0000000;
        }
    }
    o->x += acc[0];
    o->z += acc[2];
    if (acc[0] != 0 || acc[2] != 0 || flags != 0) {
        if (arg0 == 2 && (abs(acc[0]) >= 0x61 || abs(acc[2]) >= 0x61)) {
            acc[2] = 0;
            acc[0] = 0;
            func_8009954C();
            Sound_PlaySE_800878D0(0x79);
            sv.vx = D_800F5AE0_rcCar.unk24;
            sv.vy = D_800F5AE0_rcCar.unk28;
            sv.vz = D_800F5AE0_rcCar.unk2C;
            Effect_Spawn_80069918(0x102, &sv);
        }
        o->unk2C = flags;
        if (acc[0] != 0) {
            o->vx += acc[0];
        }
        if (acc[2] != 0) {
            o->vz += acc[2];
        }
    }
    if (maxv < z) return z;
    return maxv;
}
