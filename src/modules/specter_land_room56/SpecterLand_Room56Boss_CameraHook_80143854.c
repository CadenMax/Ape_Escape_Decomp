#include "ctx.h"
#include "room56boss.h"
#include "player.h"

typedef struct Entity {
    u8 pad0[0x38];
    s32 dist;                           // CameraActor.dist: eased toward the wanted distance - 0x12C
} Entity;

typedef struct MyVec {
    s16 vx, vy, vz, pad;
} MyVec;

typedef struct Spad {
    u16 eyeTargetX;                     // eye target x (Camera_EaseEye)
    s16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z (clamped to 0x9C4)
    u16 unk6;
    u16 atTargetX;                      // look-at target x (Camera_EaseAt): boss part 0 posX
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z: boss part 0 posZ
    u16 unkE;
    u16 focusX;                         // focus x: Spike
    u16 focusY;                         // focus y: Spike - 0x80
    u16 focusZ;                         // focus z: Spike
} Spad;

extern Room56BossCtl D_80144BE8_bossCtl;
extern Room56BossPart D_80144460_bossParts[];
extern Player D_800EC2A0_player;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern u16 D_800AE9D0_rand1;

extern s32 VectorNormalSS(MyVec *, MyVec *);
extern s32 SquareRoot0(s32);
extern void Slingshot_AimMarker_8004AF98(Entity *);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);

s32 SpecterLand_Room56Boss_CameraHook_80143854(Entity *a) {
    MyVec v;
    Spad *sp = (Spad *)0x1F800000;
    Room56BossPart *o = D_80144460_bossParts;
    s32 d;
    s32 h;
    s32 e;
    u8 k;

    if (D_80144BE8_bossCtl.dormant != 0) {
        return 0;
    }

    v.vy = 0;
    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY - 0x80;
    sp->focusZ = D_800EC2A0_player.posZ;
    sp->atTargetX = o->posX;
    sp->atTargetZ = o->posZ;
    v.vx = sp->atTargetX - sp->focusX;
    v.vz = sp->atTargetZ - sp->focusZ;
    d = SquareRoot0(VectorNormalSS(&v, &v));
    if (d < 0x600) {
        d = 0x600;
    }

    if (d > 0xA00) {
        d = 0xA00;
    }

    h = d / 2;
    sp->atTargetY = h - 0x3600;
    sp->eyeTargetX = sp->focusX - ((v.vx * a->dist) >> 12);
    e = -0x2F40 - d / 3;
    sp->eyeTargetY = e;
    sp->eyeTargetZ = sp->focusZ - ((v.vz * a->dist) >> 12);
    if ((s16)sp->eyeTargetZ > 0x9C4) {
        sp->eyeTargetZ = 0x9C4;
    }

    if (D_80144BE8_bossCtl.phase == 0) {
        if (D_80144BE8_bossCtl.state == 6) {
            sp->atTargetY = h - 0x3800;
        } else if (D_80144BE8_bossCtl.state == 7 || D_80144BE8_bossCtl.state == 8) {
            d = 0x9C4;
            sp->atTargetY = h - 0x3400;
            sp->eyeTargetY = e - 0x4B0;
        } else if (D_80144BE8_bossCtl.state == 4) {
            d = 0x898;
            sp->atTargetY = h - 0x3470;
            sp->eyeTargetY = e - 0x200;
        } else if (D_80144BE8_bossCtl.state == 1 || D_80144BE8_bossCtl.state == 2) {
            sp->atTargetY = h - 0x3680;
            d = ((((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) - 0x7F) * 3 + 0x6A4;
            sp->eyeTargetY = (u16)(e + (u16)(((((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)) >> 8) & 0x3F) - 0x20));
        } else if (D_80144BE8_bossCtl.state == 13 || D_80144BE8_bossCtl.state == 14 || o[3].attach == 2 || o[4].attach == 2) {
            d = 0xAF0;
            sp->atTargetY += 0x200;
            sp->eyeTargetY -= 0x5DC;
        } else if (D_80144BE8_bossCtl.state == 12) {
            d = 0x834;
            sp->eyeTargetX = (s16)sp->eyeTargetX / 4;
            sp->eyeTargetY = -0x30C0;
        }
    } else if (D_80144BE8_bossCtl.phase == 1) {
        if (D_80144BE8_bossCtl.state == 7) {
            d = 0x834;
            sp->eyeTargetX = (s16)sp->eyeTargetX / 4;
            sp->eyeTargetY = -0x30C0;
        }

        if (D_80144BE8_bossCtl.state == 8) {
            d = 0x3E8;
            sp->atTargetY -= 0x80;
            sp->eyeTargetY += 0x80;
        } else if (D_80144BE8_bossCtl.state == 9) {
            d = 0xAF0;
            sp->eyeTargetY -= 0x230;
        } else if (D_80144BE8_bossCtl.state >= 1 && D_80144BE8_bossCtl.state <= 4) {
            d = 0xAF0;
            sp->atTargetY += 0x200;
            sp->eyeTargetY -= 0x5DC;
        }
    }

    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        Slingshot_AimMarker_8004AF98(a);
    }

    a->dist = (a->dist + (d - 0x12C)) / 2;
    Camera_EaseAt_80047578(a, 0x10, 0x18, 0x10);
    Camera_EaseEye_80047484(a, 8, 0x18, 8);
    return 1;
}
