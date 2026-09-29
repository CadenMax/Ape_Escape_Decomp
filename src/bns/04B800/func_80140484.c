#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x18];
    u16 unk18;
    u8 pad1A[0x2C - 0x1A];
    s16 unk2C;
    u8 pad2E[0x38 - 0x2E];
} Obj;

typedef struct Big {
    u8 pad[0x8214];
    Obj *objs;
} Big;

typedef struct Node {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Node;

typedef struct Player {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x46 - 0x30];
    s16 unk46;
} Player;

typedef struct XZ {
    s16 x;
    s16 z;
} XZ;

typedef struct Spawn {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xC];
    SVECTOR unk18;
    s16 unk20;
    u8 pad22[2];
    s16 unk24;
    s16 unk26;
} Spawn;

typedef struct Ctrl {
    s16 unk0;
    s16 state;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Ctrl;

extern Big D_800EC410;
extern Node *D_800B4E24;
extern Player D_800EC2A0_player;

extern void Sound_StopSE_80088144(s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_8006AAC0(SVECTOR *, s32, s32);
extern void func_8004BD2C(void);
extern void func_80087C0C(s32, s32, s32, Obj *);
extern void func_8002FCE0(SVECTOR *, s32);
extern u32 func_800934D8(XZ *, XZ *, s16, VECTOR *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern Spawn *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Spawn *, s32);

s32 func_80140484(Ctrl *c) {
    SVECTOR v;
    VECTOR w;
    XZ a;
    XZ b;
    Obj *obj;
    Node *node;
    Spawn *sp;
    s32 dx, dz;
    u32 r;

    if (c->unkC < 0) {
        return 0;
    }
    if (c->state != 0) {
        return 0;
    }
    obj = &D_800EC410.objs[c->unk4];
    if (c->unkA == 0) {
        Sound_StopSE_80088144(0xB1, c->unk14);
        Sound_StopSE_80088144(0xB2, c->unk16);
        Sound_PlaySE_800878D0(0xB3);
        Sound_PlaySE_800878D0(0xB4);
        obj->unk18 |= 0x8000;
        c->state = 1;
        D_800B4E24[c->unkC].unk16 = 0;
        dx = c->unk10 / 2 * func_8002FB70(c->unk6) / 4096;
        dz = c->unk10 / 2 * func_8002FC40(c->unk6) / 4096;
        v.vx = D_800B4E24[c->unkC].unk10 + dx;
        v.vz = D_800B4E24[c->unkC].unk14 + dz;
        v.vy = D_800B4E24[c->unkC].unk12;
        func_8006AAC0(&v, c->unkC, 1);
        v.vx = D_800B4E24[c->unkC].unk10 - dx;
        v.vz = D_800B4E24[c->unkC].unk14 - dz;
        func_8006AAC0(&v, c->unkC, 1);
        func_8004BD2C();
        return 0;
    }
    func_80087C0C(0xB1, c->unk14, 0x1800, obj);
    func_80087C0C(0xB2, c->unk16, 0x1800, obj);
    if (c->unkA > 0) {
        obj->unk2C = -0x1000 / c->unkA;
    } else {
        obj->unk2C = 0;
    }
    c->unk6 += c->unkA;
    if (c->unk6 > 0x1000) {
        c->unk6 -= 0x1000;
    } else if (c->unk6 < 0) {
        c->unk6 += 0x1000;
    }
    v.vz = 0;
    v.vx = 0;
    v.vy = c->unk6;
    func_8002FCE0(&v, D_800B4E24[c->unkC].unk1C);
    node = (Node *)((c->unkC << 5) + (u32)D_800B4E24);
    if (node->unk12 < D_800EC2A0_player.unk28 - D_800EC2A0_player.unk46) {
        return 0;
    }
    if (D_800EC2A0_player.unk28 < node->unk12) {
        return 0;
    }
    a.x = node->unk10;
    a.z = D_800B4E24[c->unkC].unk14;
    b.x = D_800EC2A0_player.unk24;
    b.z = D_800EC2A0_player.unk2C;
    r = func_800934D8(&a, &b, -c->unk6, &w);
    if (c->unk10 < r) {
        return 0;
    }
    if (w.vz < c->unkE) {
        v.vy = 0;
        v.vx = D_800EC2A0_player.unk24 - w.vx;
        v.vz = D_800EC2A0_player.unk2C - w.vy;
        func_80030200(&v, &v);
        sp = func_80072280();
        if (sp != 0) {
            sp->unk18 = v;
            sp->unk0 = w.vx;
            sp->unk4 = D_800B4E24[c->unkC].unk12;
            sp->unk8 = w.vy;
            sp->unk20 = c->unkE;
            sp->unk24 = 1;
            sp->unk26 = 0x202;
            Collision_Set_80071EA4(6, sp, 0);
        }
    }
    return 0;
}
