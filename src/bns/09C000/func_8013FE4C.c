#include "ctx.h"

typedef struct {
    u16 x, y, z;
    s16 rx, ry, rz;
    u8 padC[4];
} Node;

typedef struct {
    u8 pad0[0x821C];
    Node *unk821C;
} Main;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[2];
    u16 unk8;
    u8 padA[0x14 - 0xA];
    s32 unk14;
    s32 unk18;
} Base;

typedef struct {
    u32 *unk0;
    u8 pad4[0xC];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad16[0x1C - 0x16];
    MATRIX *unk1C;
} Model;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[2];
    s16 unk8;
    u8 padA[4];
    s16 unkE;
    u8 pad10[0x10];
    s16 unk20;
    s16 unk22;
    u8 pad24[0x12];
    s16 unk36;
} Obj;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Player;

extern Main D_800EC410;
extern Base D_800E7940;
extern Model *D_800B4E24;
extern Player D_800EC2A0_player;
extern s16 D_801434CC;
extern s16 D_801434CE;
extern s16 D_801434D0;
extern s32 D_800E7958;

extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_80031380(MATRIX *, MATRIX *);
extern void func_80031490(MATRIX *, MATRIX *);
extern void func_80066E0C(MATRIX *, s32, s32, s32);
extern s16 func_80088ACC(Obj *);
extern void func_80140430(Obj *);
extern void func_801408CC(Obj *);
extern void func_80140988(Obj *);

s32 func_8013FE4C(Obj *o) {
    SVECTOR rot;
    MATRIX m1;
    MATRIX m2;
    Node *t;
    MATRIX *m;
    u16 x;
    u16 y;
    u16 z;

    if (o->unk22 < 0) {
        return 0;
    }
    t = &D_800EC410.unk821C[o->unk22];
    x = t->x + D_800E7940.unk0;
    y = t->y + D_800E7940.unk8;
    z = t->z + D_800E7940.unk4;
    if (o->unkE >= 0) {
        D_800B4E24[o->unkE].unk10 = x;
        D_800B4E24[o->unkE].unk12 = y;
        D_800B4E24[o->unkE].unk14 = z;
        if ((*D_800B4E24[o->unkE].unk0 & 0xF) == 3) {
            if (o->unk36 != 4) {
                D_800EC2A0_player.unk24 = (s16)x;
                D_800EC2A0_player.unk28 = (s16)y;
                D_800EC2A0_player.unk2C = (s16)z;
            }
            rot.vx = ((-t->rx / 100) << 12) / 360;
            rot.vy = ((-t->ry / 100) << 12) / 360;
            rot.vz = ((-t->rz / 100) << 12) / 360;
            m = D_800B4E24[o->unkE].unk1C;
            func_8002FCE0(&rot, m);
            rot.vx = 0;
            rot.vy = 0;
            rot.vz = 0;
            if (D_801434CC == 0) {
                if (D_800E7940.unk14 != 0) {
                    rot.vz = ((D_800E7940.unk14 * 30 / 128) << 12) / 360;
                }
                if (D_800E7940.unk18 != 0) {
                    rot.vx = D_800E7940.unk18;
                }
            } else {
                rot.vz = (D_801434D0 << 12) / 360;
                rot.vx = (D_801434CE << 12) / 360;
                D_801434D0 += 30;
                D_801434CE += 10;
            }
            func_8002FCE0(&rot, &m1);
            func_80031380(m, &m1);
            m2.m[2][2] = 0x1000;
            m2.m[0][0] = 0x1000;
            m2.m[0][1] = 0;
            m2.m[2][0] = 0;
            m2.m[0][2] = 0;
            m2.m[1][0] = 0;
            m2.m[1][2] = 0;
            m2.m[2][1] = D_800E7958 * 6;
            m2.m[1][1] = 0x1000 - abs(D_800E7958 * 2);
            func_80031490(&m1, &m2);
            *m = m1;
            if (o->unk36 != 4) {
                func_80066E0C(m, 0, -o->unk8, 0);
            }
        }
    }
    o->unk0 = x;
    o->unk2 = y;
    o->unk4 = z;
    o->unk20 = func_80088ACC(o);
    switch (o->unk36) {
    case 0:
    case 4:
        func_80140430(o);
        return 0;
    case 1:
        func_801408CC(o);
        return 0;
    case 2:
        func_80140988(o);
        break;
    case 3:
        break;
    }
    return 0;
}
