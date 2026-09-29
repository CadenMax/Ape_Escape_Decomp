#include "ctx.h"

typedef struct Obj {
    u8 pad0[0x1C];
    s16 unk1C;
    u8 pad1E[0x38 - 0x1E];
} Obj;

typedef struct Ent {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x14];
} Ent;

typedef struct Big {
    u8 pad[0x8214];
    Obj *objs;
    u8 pad8218[0x10];
    Ent *ents;
} Big;

typedef struct Node {
    u32 *unk0;
    u8 pad4[0xC];
    u8 unk10[0xC];
    s32 unk1C;
} Node;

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
extern s32 D_801413E8;
extern Node *D_800B4E24;
extern u16 D_800AE9D0;
extern u8 D_80141240[];

extern s32 func_800879B8(s32, s32);
extern void func_80087C0C(s32, s32, s32, void *);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern void Sound_StopSE_80088144(s32, s32);
extern void func_8002FCE0(SVECTOR *, s32);

#define RAND0() (t = D_800AE9D0 * 5 + 1, D_800AE9D0 = t, t >> 8)

s32 func_8013FC64(Ctrl *c) {
    SVECTOR rot;
    SVECTOR pos;
    Obj *obj;
    Node *node;
    s32 a, b;
    s32 spd;
    u16 t;

    obj = &D_800EC410.objs[c->unk4];
    if (c->unk8 >= 0) {
        a = D_800EC410.ents[c->unk8].unk2;
    }
    if (c->unkA >= 0) {
        b = D_800EC410.ents[c->unkA].unk2;
    }
    if (a == 1 || b == 1) {
        if (c->state == 2) {
            c->unk6 = 0;
        } else {
            c->state = 1;
            if (D_801413E8 < 0) {
                D_801413E8 = func_800879B8(1, 0xAD);
            }
        }
    }
    pos.vz = 0x1400;
    pos.vx = (RAND0() - 0x80) * 3 - 0x300;
    pos.vy = (RAND0() - 0x80) * 3 - 0xC00;
    switch (c->state) {
    case 0:
        spd = 0;
        break;
    case 1:
        if (c->unk10 < ++c->unk6) {
            spd = c->unkE;
            c->unk6 = 0;
            c->state = 2;
            break;
        }
        spd = c->unkE * c->unk6 / c->unk10;
        func_80087C0C(0xAD, D_801413E8, 0x1000, D_800B4E24[c->unkC].unk10);
        Effect_SpawnFrom_8006974C(0xC9, &pos, D_80141240, 0);
        break;
    case 2:
        spd = c->unkE;
        if (c->unk12 < ++c->unk6) {
            c->state = 3;
            c->unk6 = c->unk10;
        }
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240, 0);
        break;
    case 3:
        if (--c->unk6 < 0) {
            spd = 0;
            c->unk6 = 0;
            c->state = 0;
            Sound_StopSE_80088144(0xAD, D_801413E8);
            D_801413E8 = -1;
            break;
        }
        spd = c->unkE * c->unk6 / c->unk10;
        func_80087C0C(0xAD, D_801413E8, 0x1000, D_800B4E24[c->unkC].unk10);
        Effect_SpawnFrom_8006974C(0xC8, &pos, D_80141240, 0);
        break;
    }
    c->unk14 += spd;
    if (c->unk14 > 360) {
        c->unk14 -= 360;
    }
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = (c->unk14 << 12) / 360;
    node = (Node *)((c->unkC << 5) + (u32)D_800B4E24);
    if ((*node->unk0 & 0xF) == 3) {
        func_8002FCE0(&rot, node->unk1C);
    }
    obj->unk1C = spd * c->unk16 / c->unkE;
    return 0;
}
