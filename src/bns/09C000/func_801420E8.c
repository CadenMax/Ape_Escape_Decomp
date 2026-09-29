#include "ctx.h"
#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x1C - 0x16];
    MATRIX *unk1C;
} Model;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 padA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Door;

typedef struct {
    s32 x, y, z;
    u8 padC[0xC];
    SVECTOR rot;
    s16 unk20;
    s16 pad22;
    s16 unk24;
    s16 unk26;
} Eff;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x46 - 0x30];
    s16 unk46;
} Player;

extern Model *D_800B4E24;
extern s32 D_800EC2C4;
extern s32 D_800EC2CC;
extern Player D_800EC2A0_player;

extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8002FB70(s32);
extern void func_8002FCE0(SVECTOR *, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern Eff *func_80072280(void);
extern void Collision_Set_80071EA4(s32, Eff *, s32);

s32 func_801420E8(Door *o) {
    SVECTOR rot;
    SVECTOR out;
    MATRIX m;
    s32 a;
    s32 s;
    s32 base;
    s32 h;
    s32 off;
    Eff *e;

    rot.vz = 0;
    rot.vy = 0;
    rot.vx = 0;
    switch (o->unk2) {
    case 0:
        if (ABS(D_800EC2CC - D_800B4E24[o->unkC].unk14) < o->unk8 && D_800EC2C4 < -0x200) {
            o->unk2 = 1;
            o->unk6 = 0;
            Sound_PlaySE_800878D0(0x1A);
        }
        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->unkE) << 12) / 360;
        rot.vz = a;
        func_8002FCE0(&rot, D_800B4E24[o->unkC].unk1C);
        break;
    case 1:
        if (++o->unk6 > o->unk12) {
            a = ((-o->unk10) << 12) / 360;
            o->unk6 = 0;
            o->unk2 = 2;
            Sound_PlaySE_800878D0(0x60);
        } else {
            s = func_8002FB70((o->unk6 << 10) / o->unk12);
            a = ((-o->unkE) << 12) / 360 + (ABS(o->unk10 - o->unkE) * s) / 360;
        }
        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        func_8002FCE0(&rot, D_800B4E24[o->unkC].unk1C);
        break;
    case 2:
        if (++o->unk6 > o->unk14) {
            o->unk2 = 3;
            o->unk6 = o->unk12;
        }
        rot.vy = 0;
        rot.vx = 0;
        a = ((-o->unk10) << 12) / 360;
        rot.vz = a;
        func_8002FCE0(&rot, D_800B4E24[o->unkC].unk1C);
        break;
    case 3:
        if (--o->unk6 <= 0) {
            a = ((-o->unkE) << 12) / 360;
            o->unk2 = 0;
            o->unk6 = 0;
        } else {
            base = ((-o->unkE) << 12) / 360;
            a = base + (((ABS(o->unk10 - o->unkE) * o->unk6) / o->unk12) << 12) / 360;
        }
        rot.vy = 0;
        rot.vx = 0;
        rot.vz = a;
        func_8002FCE0(&rot, D_800B4E24[o->unkC].unk1C);
        break;
    case 4:
        break;
    }
    if (o->unkC < 0) {
        return 0;
    }
    rot.vy = 0;
    rot.vx = 0;
    rot.vz = a;
    func_8002FCE0(&rot, &m);
    rot.vx = 0;
    rot.vy = 0x980;
    rot.vz = 0;
    func_800300D0(&m, &rot, &out);
    if (ABS(D_800EC2CC - D_800B4E24[o->unkC].unk14) < 0x80) {
        if (ABS(D_800EC2C4 - D_800B4E24[o->unkC].unk10) < abs(out.vx)) {
            h = D_800B4E24[o->unkC].unk12 - (out.vy * ABS(D_800EC2C4 - D_800B4E24[o->unkC].unk10)) / abs(out.vx);
            if (D_800EC2A0_player.unk28 < h) {
                return 0;
            }
            if (D_800EC2A0_player.unk28 - D_800EC2A0_player.unk46 > h + 0x200) {
                return 0;
            }
            rot.vy = 0;
            rot.vx = 0;
            if (D_800B4E24[o->unkC].unk14 < D_800EC2A0_player.unk2C) {
                rot.vz = 0x1000;
                off = -0x80;
            } else {
                rot.vz = -0x1000;
                off = 0x80;
            }
            e = func_80072280();
            if (e != 0) {
                e->rot = rot;
                e->x = D_800EC2A0_player.unk24;
                e->y = D_800EC2A0_player.unk28;
                e->z = D_800EC2A0_player.unk2C + off;
                e->unk20 = 0x100;
                e->unk24 = 1;
                e->unk26 = 0x202;
                Collision_Set_80071EA4(6, e, 0);
            }
        }
    }
    return 0;
}
