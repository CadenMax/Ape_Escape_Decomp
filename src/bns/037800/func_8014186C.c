#include "ctx.h"
#include "player.h"

typedef struct Stick {
    s8 b0;
    s8 x;
    s8 b2;
    s8 y;
} Stick;

typedef struct Obj {
    /* 0x000 */ u8 pad00[0x14];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ u8 pad1C[0x8];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 unk38;
    /* 0x03C */ u8 pad3C[0x20];
    /* 0x05C */ u16 unk5C;
    /* 0x05E */ u8 pad5E[2];
    /* 0x060 */ SVECTOR unk60;
    /* 0x068 */ u8 pad68[0x8];
    /* 0x070 */ s32 unk70;
    /* 0x074 */ u8 pad74[4];
    /* 0x078 */ s16 unk78;
    /* 0x07A */ s16 unk7A;
    /* 0x07C */ s16 unk7C;
    /* 0x07E */ u8 pad7E[0xE];
    /* 0x08C */ u8 unk8C;
    /* 0x08D */ u8 unk8D;
    /* 0x08E */ u8 pad8E[0x12];
    /* 0x0A0 */ Stick unkA0;
    /* 0x0A4 */ s16 unkA4;
    /* 0x0A6 */ s16 unkA6;
    /* 0x0A8 */ s16 unkA8;
    /* 0x0AA */ s16 unkAA;
    /* 0x0AC */ u8 padAC[0x58];
    /* 0x104 */ s32 unk104;
    /* 0x108 */ s32 unk108;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ s32 unk110;
    /* 0x114 */ s32 unk114;
    /* 0x118 */ s32 unk118;
    /* 0x11C */ s32 unk11C;
    /* 0x120 */ s32 unk120;
    /* 0x124 */ s32 unk124;
    /* 0x128 */ s32 unk128;
    /* 0x12C */ s32 unk12C;
    /* 0x130 */ u8 pad130[8];
    /* 0x138 */ u16 unk138;
    /* 0x13A */ u16 unk13A;
    /* 0x13C */ s16 unk13C;
    /* 0x13E */ s16 unk13E;
} Obj;

typedef struct HwBlk {
    /* 0x00 */ u8 pad00[0xA];
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u8 pad0C[4];
    /* 0x10 */ u16 unk10;
} HwBlk;

typedef struct DrawBuf {
    u8 data[0x4078];
} DrawBuf;

typedef struct GfxCtx {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x70];
    /* 0x80 */ DrawBuf buf[2];
} GfxCtx;

typedef struct PadInfo {
    u8 pad[0x158];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} PadInfo;

extern Obj *D_800B4E84;
extern Player D_800EC2A0_player;
extern Stick D_800E5480;
extern s32 D_800E5584;
extern s32 D_800E5588;
extern s32 D_800EC0D4_gravt;
extern u8 D_800E69C2;
extern GfxCtx D_800EC410;
extern SVECTOR D_800F4BF0[];
extern s32 D_800E7DC0;
extern PadInfo D_800E53E0;

extern s32 Ground_HeightAt_800433D0(s32, s32, s32, s32 *);
extern s32 func_80079858(s32, s32, s32);
extern void func_80014824(SVECTOR *, s32);
extern void func_80014D90(Player *);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_800308B0(s32, MATRIX *);
extern void func_80015524(void *, s32);
extern void Model_ProjectVerts_80016A80(void *);
extern void Model_Draw_80017CF4(void *, s32 *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800669FC(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8007B3D4(s32);
extern void func_8004B85C(void);
extern void func_8006C018(void);

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void func_8014186C(void) {
    Obj *a;
    s32 v;
    s32 ang;
    s32 dx;
    s32 dz;
    s32 saved;
    MATRIX m;
    Stick *pad;
    s32 t;

    a = D_800B4E84;
    D_800EC2A0_player.groundY = Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, (s32 *)&D_800EC2A0_player.unk104);
    pad = &D_800E5480;
    a->unkA0 = *pad;
    D_800EC2A0_player.unk13A = D_800EC2A0_player.unk138;
    D_800EC2A0_player.unk138 = func_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.stateFlags = 1;
    if ((D_800EC2A0_player.unk138 >> 12) == 1) {
        D_800EC2A0_player.unk13E = ((HwBlk *)0x1F8003D4)->unkA;
        D_800EC2A0_player.unk13C = ((HwBlk *)0x1F8003D4)->unkA - ((HwBlk *)0x1F8003D4)->unk10;
        if (D_800EC2A0_player.posY - D_800EC2A0_player.unk13C > 0x20) {
            D_800EC2A0_player.unk10C -= 0x3000;
        } else if (D_800EC2A0_player.moveY < 0) {
            D_800EC2A0_player.moveY = 0;
            D_800EC2A0_player.unk10C = 0;
        }
        a->unk78 = D_800EC2A0_player.posX;
        a->unk7A = D_800EC2A0_player.posY;
        a->unk7C = D_800EC2A0_player.posZ;
    } else {
        if (D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
            D_800EC2A0_player.posX = a->unk78;
            D_800EC2A0_player.posY = a->unk7A;
            D_800EC2A0_player.posZ = a->unk7C;
            D_800EC2A0_player.moveX = -D_800EC2A0_player.velX;
            D_800EC2A0_player.moveZ = -D_800EC2A0_player.velZ;
            D_800EC2A0_player.moveY = 0;
        }
        D_800EC2A0_player.unk10C += D_800EC0D4_gravt << 7;
    }
    D_800EC2A0_player.moveX = CLAMP(D_800EC2A0_player.moveX, -0x20, 0x20);
    D_800EC2A0_player.moveZ = CLAMP(D_800EC2A0_player.moveZ, -0x20, 0x20);
    D_800EC2A0_player.velX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.unk108;
    D_800EC2A0_player.velZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.unk110;
    D_800EC2A0_player.velY = D_800EC2A0_player.unk118 = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk110 = 0;
    D_800EC2A0_player.unk10C = 0;
    D_800EC2A0_player.unk108 = 0;
    D_800EC2A0_player.velY = CLAMP(D_800EC2A0_player.velY, -0x1E000, 0x1E000);

    dx = 0;
    if (D_800E69C2 != 1) {
        dz = 0;
        if (pad->x > 100) {
            a->unkA4++;
        } else if (pad->x < -100) {
            a->unkA4--;
        } else {
            a->unkA4 = 0;
            a->unkA8 = 0;
        }
        if (pad->y > 100) {
            a->unkA6++;
        } else if (pad->y < -100) {
            a->unkA6--;
        } else {
            a->unkA6 = 0;
        }
        if ((a->unkA4 >= 0x10 && a->unkA6 >= 0x10) || (a->unkA4 < -0xF && a->unkA6 < -0xF)) {
            a->unkAA = a->unkA8;
        }
        if (a->unkA4 >= 0xF) {
            a->unkA4 = 0xF;
            ang = a->unkA8 + 0x100;
            v = -func_8002FB70(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.x = t;
            v = func_8002FC40(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.b0 = t;
            a->unkA8 = ang & 0xFFF;
        } else if (a->unkA4 < -0xE) {
            a->unkA4 = -0xF;
            ang = a->unkA8 + 0xF00;
            v = -func_8002FB70(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.x = t;
            v = func_8002FC40(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.b0 = t;
            a->unkA8 = ang & 0xFFF;
        }
        if (a->unkA0.b0 > 0x50) {
            if (a->unkA4 >= 0xF) {
                dx -= 0x20;
                dz += 0x100;
            } else if (a->unkA4 < -0xE) {
                dx += 0x20;
                dz -= 0x100;
            } else {
                dx -= D_800E5584 >> 6;
                dz += D_800E5584 >> 4;
            }
            if (!(a->unk8C & 1)) {
                a->unk8C = 0x11;
                Sound_PlaySE_800878D0(0xB0);
            } else {
                a->unk8C = 1;
            }
        } else {
            if (a->unk8C & 1) {
                a->unk8C = 0x10;
            } else {
                a->unk8C = 0;
            }
        }
        if (a->unkA6 >= 0xF) {
            a->unkA6 = 0xF;
            ang = a->unkAA + 0x100;
            v = -func_8002FB70(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.y = t;
            v = -func_8002FC40(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.b2 = t;
            a->unkAA = ang & 0xFFF;
        } else if (a->unkA6 < -0xE) {
            a->unkA6 = -0xF;
            ang = a->unkAA + 0xF00;
            v = -func_8002FB70(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.y = t;
            v = -func_8002FC40(ang) >> 5;
            t = CLAMP(v, -0x7F, 0x7F);
            a->unkA0.b2 = t;
            a->unkAA = ang & 0xFFF;
        }
        if (a->unkA0.b2 < -0x50) {
            if (a->unkA6 >= 0xF) {
                dx += 0x20;
                dz += 0x100;
            } else if (a->unkA6 < -0xE) {
                dx -= 0x20;
                dz -= 0x100;
            } else {
                dx -= D_800E5588 >> 6;
                dz -= D_800E5588 >> 4;
            }
            if (!(a->unk8D & 1)) {
                a->unk8D = 0x11;
                Sound_PlaySE_800878D0(0xB0);
            } else {
                a->unk8D = 1;
            }
        } else {
            if (a->unk8D & 1) {
                a->unk8D = 0x10;
            } else {
                a->unk8D = 0;
            }
        }
        Matrix_Identity_8004639C(&m);
        func_800308B0(dx, &m);
        func_800300D0(&m, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
        D_800EC2A0_player.unk108 += (D_800EC2A0_player.dir.vx * dz) >> 2;
        D_800EC2A0_player.unk110 += (D_800EC2A0_player.dir.vz * dz) >> 2;
    }
    D_800EC2A0_player.unk120 += D_800EC2A0_player.unk108;
    D_800EC2A0_player.velY += D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk128 += D_800EC2A0_player.unk110;
    D_800EC2A0_player.unk120 = CLAMP(D_800EC2A0_player.unk120, -0x14000, 0x14000);
    D_800EC2A0_player.unk128 = CLAMP(D_800EC2A0_player.unk128, -0x14000, 0x14000);
    func_800669FC(dz == 0 ? 0x2AA : 0x3000);
    D_800EC2A0_player.moveX = D_800EC2A0_player.unk120 / 4096;
    D_800EC2A0_player.moveY = D_800EC2A0_player.velY / 4096;
    D_800EC2A0_player.moveZ = D_800EC2A0_player.unk128 / 4096;
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk120 - (D_800EC2A0_player.moveX << 12);
    D_800EC2A0_player.unk10C = D_800EC2A0_player.velY - (D_800EC2A0_player.moveY << 12);
    D_800EC2A0_player.unk110 = D_800EC2A0_player.unk128 - (D_800EC2A0_player.moveZ << 12);
    D_800EC2A0_player.velX = D_800EC2A0_player.moveX;
    D_800EC2A0_player.velZ = D_800EC2A0_player.moveZ;
    D_800EC2A0_player.unk118 = D_800EC2A0_player.moveY;
    func_80014824(&D_800EC2A0_player.dir, a->unk14);
    a->unk24 = D_800EC2A0_player.posX;
    a->unk28 = D_800EC2A0_player.posY + (func_8002FB70(D_800EC410.unk0 << 6) >> 9);
    a->unk2C = D_800EC2A0_player.posZ;
    D_800F4BF0[0].vx = 0;
    D_800F4BF0[0].vy = 0x800;
    D_800F4BF0[0].vz = 0;
    D_800F4BF0[1].vx = 0x400 - (a->unkA0.y << 2);
    D_800F4BF0[1].vy = 0;
    D_800F4BF0[1].vz = (a->unkA0.b2 << 2) - 0x480;
    D_800F4BF0[2].vx = (a->unkA0.x << 2) + 0x400;
    D_800F4BF0[2].vy = 0;
    D_800F4BF0[2].vz = (a->unkA0.b0 << 2) - 0x380;
    func_80015524(a, 3);
    Model_ProjectVerts_80016A80(a);
    Model_Draw_80017CF4(&D_800EC410.buf[D_800EC410.unkC], &D_800E7DC0, a);
    if (++D_800EC2A0_player.animFrame >= 0x1E) {
        D_800EC2A0_player.animFrame = 0;
    }
    func_80014824(&D_800EC2A0_player.dir, D_800EC2A0_player.boneMats);
    func_800308B0(0x800, (MATRIX *)D_800EC2A0_player.boneMats);
    saved = D_800EC2A0_player.animData;
    D_800EC2A0_player.animData = a->unk18;
    func_80014D90(&D_800EC2A0_player);
    D_800EC2A0_player.animData = saved;
    D_800F4BF0[4].vz -= a->unkA0.b2 << 2;
    D_800F4BF0[5].vz += a->unkA0.b0 << 2;
    D_800F4BF0[8].vz -= a->unkA0.b2 << 1;
    D_800F4BF0[9].vz += a->unkA0.b0 << 1;
    D_800F4BF0[8].vy += a->unkA0.y << 2;
    D_800F4BF0[9].vy -= a->unkA0.x << 2;
    func_80015524(&D_800EC2A0_player, 1);
    Model_ProjectVerts_80016A80(&D_800EC2A0_player);
    Model_Draw_80017CF4(&D_800EC410.buf[D_800EC410.unkC], &D_800E7DC0, &D_800EC2A0_player);
    if (D_800E53E0.unk158 & D_800E53E0.unk160 & 0xA) {
        func_8007B3D4(0);
        func_8004B85C();
    }
    func_8006C018();
}
