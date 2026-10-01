#include "ctx.h"
#include "specterboss2.h"
#include "player.h"

typedef struct Entity {
    u8 pad0[0x38];
    s32 unk38;
} Entity;

typedef struct MyVec {
    s16 vx, vy, vz, pad;
} MyVec;

typedef struct Spad {
    u16 unk0;
    s16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
} Spad;

extern Boss2Ctl D_80144BE8_bossCtl;
extern Boss2Part D_80144460_bossParts[];
extern Player D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern u16 D_800AE9D0_rand1;

extern s32 func_80030200(MyVec *, MyVec *);
extern s32 func_800303E0(s32);
extern void Slingshot_AimMarker_8004AF98(Entity *);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);

s32 SpecterLand_Boss2_CameraHook_80143854(Entity *a) {
    MyVec v;
    Spad *sp = (Spad *)0x1F800000;
    Boss2Part *o = D_80144460_bossParts;
    s32 d;
    s32 h;
    s32 e;
    u8 k;

    if (D_80144BE8_bossCtl.dormant != 0) {
        return 0;
    }
    v.vy = 0;
    sp->unk10 = D_800EC2A0_player.posX;
    sp->unk12 = D_800EC2A0_player.posY - 0x80;
    sp->unk14 = D_800EC2A0_player.posZ;
    sp->unk8 = o->posX;
    sp->unkC = o->posZ;
    v.vx = sp->unk8 - sp->unk10;
    v.vz = sp->unkC - sp->unk14;
    d = func_800303E0(func_80030200(&v, &v));
    if (d < 0x600) {
        d = 0x600;
    }
    if (d > 0xA00) {
        d = 0xA00;
    }
    h = d / 2;
    sp->unkA = h - 0x3600;
    sp->unk0 = sp->unk10 - ((v.vx * a->unk38) >> 12);
    e = -0x2F40 - d / 3;
    sp->unk2 = e;
    sp->unk4 = sp->unk14 - ((v.vz * a->unk38) >> 12);
    if ((s16)sp->unk4 > 0x9C4) {
        sp->unk4 = 0x9C4;
    }
    if (D_80144BE8_bossCtl.phase == 0) {
        if (D_80144BE8_bossCtl.state == 6) {
            sp->unkA = h - 0x3800;
        } else if (D_80144BE8_bossCtl.state == 7 || D_80144BE8_bossCtl.state == 8) {
            d = 0x9C4;
            sp->unkA = h - 0x3400;
            sp->unk2 = e - 0x4B0;
        } else if (D_80144BE8_bossCtl.state == 4) {
            d = 0x898;
            sp->unkA = h - 0x3470;
            sp->unk2 = e - 0x200;
        } else if (D_80144BE8_bossCtl.state == 1 || D_80144BE8_bossCtl.state == 2) {
            sp->unkA = h - 0x3680;
            d = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x7F) * 3 + 0x6A4;
            sp->unk2 = (u16)(e + (u16)(((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) & 0x3F) - 0x20));
        } else if (D_80144BE8_bossCtl.state == 13 || D_80144BE8_bossCtl.state == 14 || o[3].attach == 2 || o[4].attach == 2) {
            d = 0xAF0;
            sp->unkA += 0x200;
            sp->unk2 -= 0x5DC;
        } else if (D_80144BE8_bossCtl.state == 12) {
            d = 0x834;
            sp->unk0 = (s16)sp->unk0 / 4;
            sp->unk2 = -0x30C0;
        }
    } else if (D_80144BE8_bossCtl.phase == 1) {
        if (D_80144BE8_bossCtl.state == 7) {
            d = 0x834;
            sp->unk0 = (s16)sp->unk0 / 4;
            sp->unk2 = -0x30C0;
        }
        if (D_80144BE8_bossCtl.state == 8) {
            d = 0x3E8;
            sp->unkA -= 0x80;
            sp->unk2 += 0x80;
        } else if (D_80144BE8_bossCtl.state == 9) {
            d = 0xAF0;
            sp->unk2 -= 0x230;
        } else if (D_80144BE8_bossCtl.state >= 1 && D_80144BE8_bossCtl.state <= 4) {
            d = 0xAF0;
            sp->unkA += 0x200;
            sp->unk2 -= 0x5DC;
        }
    }
    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        Slingshot_AimMarker_8004AF98(a);
    }
    a->unk38 = (a->unk38 + (d - 0x12C)) / 2;
    Camera_EaseAt_80047578(a, 0x10, 0x18, 0x10);
    Camera_EaseEye_80047484(a, 8, 0x18, 8);
    return 1;
}
