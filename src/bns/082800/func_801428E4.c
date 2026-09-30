#include "ctx.h"
#include "player.h"

typedef struct Obj {
    /* 0x000 */ u8 pad00[0x14];
    /* 0x014 */ s32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s16 unk1C;
    /* 0x01E */ s16 unk1E;
    /* 0x020 */ s16 unk20;
    /* 0x022 */ u8 pad22[2];
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 unk28;
    /* 0x02C */ s32 unk2C;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 unk38;
    /* 0x03C */ u8 pad3C[0x14];
    /* 0x050 */ u32 unk50;
    /* 0x054 */ u8 pad54[0xC];
    /* 0x060 */ SVECTOR unk60;
    /* 0x068 */ SVECTOR unk68;
    /* 0x070 */ s32 unk70;
    /* 0x074 */ u8 pad74[0x18];
    /* 0x08C */ u8 unk8C;
    /* 0x08D */ u8 unk8D;
    /* 0x08E */ s8 unk8E;
    /* 0x08F */ u8 pad8F;
    /* 0x090 */ u8 unk90[0x74];
    /* 0x104 */ s16 unk104;
    /* 0x106 */ s16 unk106;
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
} Obj;

typedef struct GfxCtx {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 *unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x815A - 0x10];
    /* 0x815A */ u16 unk815A;
    /* 0x815C */ u8 pad815C[0x8260 - 0x815C];
    /* 0x8260 */ s16 unk8260;
    /* 0x8262 */ s16 unk8262;
    /* 0x8264 */ s16 unk8264;
    /* 0x8266 */ s16 pad8266;
    /* 0x8268 */ s16 unk8268;
    /* 0x826A */ s16 unk826A;
    /* 0x826C */ s16 unk826C;
} GfxCtx;

typedef struct PadInfo {
    u8 pad[0xA1];
    s8 unkA1;
    u8 padA2;
    s8 unkA3;
    u8 padA4[0x158 - 0xA4];
    s32 unk158;
    s32 unk15C;
    s32 unk160;
} PadInfo;

typedef struct {
    u8 pad[0x46];
    u8 unk46;
} Unk6990;

typedef struct {
    u8 pad[0x24];
    u16 unk24;
} Unk721D0;

extern Obj *D_800B4E84;
extern Player D_800EC2A0_player;
extern GfxCtx D_800EC410;
extern SVECTOR D_800F4BF0[];
extern MATRIX D_800E7DC0;
extern MATRIX D_800E9D20;
extern PadInfo D_800E53E0;
extern Unk6990 D_800E6990_cameraCtl;
extern u16 D_800AE9D0;
extern s32 D_800E5538;
extern MATRIX D_800F47F0;
extern s32 D_80144610[];
extern s32 D_80144618[];
extern SVECTOR D_80144620;

extern s32 Ground_HeightAt_800433D0(s32, s32, s32, s16 *);
extern s32 func_80079858(s32, s32, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80014824(SVECTOR *, MATRIX *);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern s16 func_800463C4(s32, s32, s32);
extern void func_80014AA4(SVECTOR *, SVECTOR *, s32, s32);
extern void func_80015524(Obj *, s32);
extern void Model_ProjectVerts_80016A80(Obj *);
extern void Model_Draw_80017CF4(void *, MATRIX *, void *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_8002FF70(MATRIX *, MATRIX *, MATRIX *);
extern void func_800161E0(void *, MATRIX *, MATRIX *);
extern void Effect_Spawn_80069918(s32, SVECTOR *);
extern void func_8006D5A8(SVECTOR *);
extern void func_8002FB20(MATRIX *);
extern void func_8002FB50(MATRIX *);
extern void func_80031250(void *, void *, void *);
extern void func_80085700(void *, SVECTOR *, s32);
extern Unk721D0 *func_800721D0(s32);
extern void Sound_PlaySE_800878D0(s32);
extern void func_8007B3D4(s32);
extern void func_8004B85C(void);
extern void func_8004B4D8(void);
extern void func_80048768(void);
extern void func_8004B530(void);

typedef struct { u16 a : 1; u16 b : 3; } Bits;

#define RAND() (D_800AE9D0 = D_800AE9D0 * 5 + 1)

void func_801428E4(void) {
    SVECTOR v;
    SVECTOR w;
    MATRIX m;
    SVECTOR r;
    SVECTOR d;
    s32 sp50[2];
    Obj *a;
    s32 ang;
    s32 t0, t1, t2;
    s32 msk;

    a = D_800B4E84;
    D_800EC2A0_player.groundY = (s16)Ground_HeightAt_800433D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ, &D_800EC2A0_player.unk104);
    D_800EC2A0_player.velX = (D_800EC2A0_player.moveX << 12) + D_800EC2A0_player.unk108;
    D_800EC2A0_player.velZ = (D_800EC2A0_player.moveZ << 12) + D_800EC2A0_player.unk110;
    D_800EC2A0_player.unk13A = D_800EC2A0_player.unk138;
    D_800EC2A0_player.unk138 = func_80079858(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    D_800EC2A0_player.unk128 = 0;
    D_800EC2A0_player.unk120 = 0;
    D_800EC2A0_player.stateFlags = 2;
    D_800EC2A0_player.unk10C += 0x7000;
    D_800EC2A0_player.velY = D_800EC2A0_player.unk118 = (D_800EC2A0_player.moveY << 12) + D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk110 = 0;
    D_800EC2A0_player.unk10C = 0;
    D_800EC2A0_player.unk108 = 0;

    if (D_800E6990_cameraCtl.unk46 != 1 && D_800EC2A0_player.groundY <= D_800EC2A0_player.posY) {
        ang = (-D_800E53E0.unkA3 + D_800E53E0.unkA1) / 4;
        m.m[0][0] = func_8002FC40(ang);
        m.m[0][1] = 0;
        m.m[0][2] = -func_8002FB70(ang);
        m.m[1][0] = 0;
        m.m[1][1] = 0x1000;
        m.m[1][2] = 0;
        m.m[2][0] = func_8002FB70(ang);
        m.m[2][1] = 0;
        m.m[2][2] = func_8002FC40(ang);
        if (D_800EC410.unk815A != 0xB) {
            func_800300D0(&m, &D_800EC2A0_player.dir, &D_800EC2A0_player.dir);
        }
        func_80014824(&D_800EC2A0_player.dir, &m);
        v.vy = 0;
        v.vx = 0;
        v.vz = -(D_800E53E0.unkA3 + D_800E53E0.unkA1) / 2;
        func_800300D0(&m, &v, &v);
        if (D_800EC410.unk815A != 0xB) {
            D_800EC2A0_player.unk108 += v.vx << 10;
            D_800EC2A0_player.unk110 += v.vz << 10;
        }
    }
    v.vy = 0x200;
    v.vx = -D_800EC2A0_player.unk104;
    v.vz = -D_800EC2A0_player.unk106;
    func_80030200(&v, &v);
    v.vx = func_800463C4(D_800EC2A0_player.unk68.vx, v.vx, 0x40);
    v.vy = func_800463C4(D_800EC2A0_player.unk68.vy, v.vy, 0x40);
    v.vz = func_800463C4(D_800EC2A0_player.unk68.vz, v.vz, 0x40);
    D_800EC2A0_player.unk120 += D_800EC2A0_player.unk108;
    D_800EC2A0_player.velY += D_800EC2A0_player.unk10C;
    D_800EC2A0_player.unk128 += D_800EC2A0_player.unk110;
    D_800EC2A0_player.moveX = D_800EC2A0_player.unk120 / 4096;
    D_800EC2A0_player.moveY = D_800EC2A0_player.velY / 4096;
    D_800EC2A0_player.moveZ = D_800EC2A0_player.unk128 / 4096;
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk120 - (D_800EC2A0_player.moveX << 12);
    D_800EC2A0_player.unk10C = D_800EC2A0_player.velY - (D_800EC2A0_player.moveY << 12);
    D_800EC2A0_player.unk110 = D_800EC2A0_player.unk128 - (D_800EC2A0_player.moveZ << 12);
    D_800EC2A0_player.velX = D_800EC2A0_player.moveX;
    D_800EC2A0_player.velZ = D_800EC2A0_player.moveZ;
    D_800EC2A0_player.unk118 = D_800EC2A0_player.moveY;
    func_80030200(&v, &D_800EC2A0_player.unk68);
    if (D_800E6990_cameraCtl.unk46 != 1) {
        func_80014AA4(&D_800EC2A0_player.dir, &D_800EC2A0_player.unk68, a->unk14, 0);
        a->unk24 = D_800EC2A0_player.posX;
        a->unk28 = D_800EC2A0_player.posY;
        a->unk2C = D_800EC2A0_player.posZ;
        D_800EC2A0_player.rootTrans[0] = a->unk1C = D_800EC2A0_player.posX;
        D_800EC2A0_player.rootTrans[1] = a->unk1E = D_800EC2A0_player.posY - 0x80;
        D_800EC2A0_player.rootTrans[2] = a->unk20 = D_800EC2A0_player.posZ;
        D_800F4BF0[0].vx = 0;
        D_800F4BF0[0].vy = 0;
        D_800F4BF0[0].vz = 0;
        D_800F4BF0[1].vx = 0;
        D_800F4BF0[1].vy = 0;
        D_800F4BF0[1].vz = 0;
        func_80015524(a, 3);
        Model_ProjectVerts_80016A80(a);
        Model_Draw_80017CF4(D_800EC410.unk8 + 0x80, &D_800E7DC0, a);
        Matrix_Identity_8004639C(&m);
        m.t[2] = 0x20;
        m.t[1] = -0xC8;
        func_8002FF70(&D_800E9D20, &m, &m);
        func_800161E0(a->unk90, &m, &D_800E7DC0);
        Model_Draw_80017CF4(D_800EC410.unk8, &D_800E7DC0, a->unk90);
    }
    if (a->unk8E < 5 && D_800E6990_cameraCtl.unk46 != 1) {
        r.vx = a->unk1C + ((RAND() >> 8) + 0xFF80); r.vy = a->unk1E - (RAND() >> 9); r.vz = a->unk20 + ((RAND() >> 8) + 0xFF80);
        Effect_Spawn_80069918(7, &r);
        if (a->unk8E < 3) {
            func_8006D5A8(&r);
        }
    }
    if (D_800EC410.unk815A != 0xB) {
        if (D_800E6990_cameraCtl.unk46 != 1) {
            if ((D_800E5538 & 0x400) && a->unk8C >= 0x1F) {
                func_8002FB20(&D_800F47F0);
                func_8002FB50(&D_800F47F0);
                func_80031250(D_80144610, &v, sp50);
                func_800300D0(&D_800F47F0, &D_80144620, &w);
                func_80085700(&v, &w, 5);
                a->unk8C = 0;
            } else {
                a->unk8C++;
            }
            if ((D_800E5538 & 0x200) && a->unk8D >= 6) {
                func_8002FB20(&D_800F47F0);
                func_8002FB50(&D_800F47F0);
                func_80031250(D_80144618, &v, sp50);
                func_800300D0(&D_800F47F0, &D_80144620, &w);
                func_80085700(&v, &w, 4);
                a->unk8D = 0;
            } else {
                a->unk8D++;
            }
        } else {
            d.vx = D_800EC410.unk8268 - D_800EC410.unk8260;
            d.vy = D_800EC410.unk826A - D_800EC410.unk8262;
            d.vz = D_800EC410.unk826C - D_800EC410.unk8264;
            func_80030200(&d, &d);
            if ((D_800E5538 & 0x400) && a->unk8C >= 0x1F) {
                func_80085700(&a->unk1C, &d, 5);
                a->unk8C = 0;
            } else {
                a->unk8C++;
            }
            if ((D_800E5538 & 0x200) && a->unk8D >= 6) {
                func_80085700(&a->unk1C, &d, 4);
                a->unk8D = 0;
            } else {
                a->unk8D++;
            }
        }
    }
    if (D_800EC2A0_player.posY >= D_800EC2A0_player.groundY) {
        u16 h = *(u16 *)0x1F8003F8; u16 k;
        k = h >> 1; h &= 1; k &= 7; if (h && k == 0) {
            a->unk8E = 0;
        }
    }
    if ((D_800EC2A0_player.contact >> 28) == 0xB) {
        { s32 n = func_800721D0(*(u16 *)&D_800EC2A0_player.contact & 0xFFF)->unk24 & 0xF; a->unk8E -= n; }
        Sound_PlaySE_800878D0(0x78);
    }
    if (a->unk8E <= 0) {
        func_8007B3D4(0);
    } else if (D_800E6990_cameraCtl.unk46 != 1 && D_800EC410.unk815A != 0xB) {
        msk = D_800E53E0.unk158 & D_800E53E0.unk160;
        if (msk & 0xA) {
            func_8007B3D4(0);
            func_8004B85C();
        } else if (msk & 1) {
            func_8004B4D8();
            func_80048768();
        }
    } else {
        if (D_800E53E0.unk158 & D_800E53E0.unk160 & 1) {
            func_8004B530();
        }
    }
}
