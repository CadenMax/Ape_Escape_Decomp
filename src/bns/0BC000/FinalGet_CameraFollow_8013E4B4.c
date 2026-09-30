#include "ctx.h"
#include "player.h"

typedef struct {
    u8 pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
} Pos;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0xC];
    u16 unkE;
} State;

typedef struct {
    s16 x, y, z, pad;
    s16 tx, ty, tz;
} Scratch;

extern Pos D_80142338_boss;
extern Player D_800EC2A0_player;
extern State D_80142320_bossCtl;
extern s8 D_800EC392_heldGadget;
extern u8 D_800E69D6_camSlingshotAim;
extern s32 FinalGet_CameraPhase2_8013E8A8(s32);
extern void func_80030200(s16 *, s16 *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);
extern void Camera_StartZoomBlur_8004CEC8(s32);
extern void func_8004AF98(s32);

// // The intro orbit writes Spike's posX into the target z (sp->tz), which looks like a bug in the original code.
s32 FinalGet_CameraFollow_8013E4B4(s32 cam) {
    Scratch *sp = (Scratch *)0x1F800000;
    Pos *obj = &D_80142338_boss;
    State *st = &D_80142320_bossCtl;
    s16 dir[4];
    s32 t, ang, r;

    if (st->unk1 >= 20) {
        return FinalGet_CameraPhase2_8013E8A8(cam);
    }
    if (st->unk0 != 0 && D_800EC2A0_player.posY < -0xA20) {
        t = st->unkE;
        ang = (t * 48 + 0x400) % 0x1000;
        sp->tx = D_800EC2A0_player.posX;
        sp->ty = D_800EC2A0_player.posY - 0x40;
        sp->tz = D_800EC2A0_player.posX;
        r = (t << 5) + 0x320;
        sp->x = sp->tx + ((func_8002FC40(ang) * r) >> 12);
        sp->y = sp->ty - (s16)((t << 5) + 0x1F4);
        sp->z = sp->tz + ((func_8002FB70(ang) * r) >> 12);
        Camera_EaseAt_80047578(cam, 2, 2, 2);
        Camera_EaseEye_80047484(cam, 2, 2, 2);
        if (st->unkE != 0) {
            st->unkE--;
        }
        if (st->unkE < 0x33) {
            Camera_StartZoomBlur_8004CEC8(4);
        }
        return 1;
    }
    dir[0] = obj->x - D_800EC2A0_player.posX;
    dir[1] = obj->y - D_800EC2A0_player.posY;
    dir[2] = obj->z - D_800EC2A0_player.posZ;
    func_80030200(dir, dir);
    sp->x = D_800EC2A0_player.posX - ((dir[0] * 45) >> 8);
    sp->y = D_800EC2A0_player.posY - 0x104;
    sp->z = D_800EC2A0_player.posZ - ((dir[2] * 45) >> 8);
    sp->tx = obj->x;
    sp->ty = obj->y;
    sp->tz = obj->z;
    if ((u8)(D_80142320_bossCtl.unk1 - 0xC) < 2) {
        sp->x = D_800EC2A0_player.posX - dir[0] / 4;
        sp->z = D_800EC2A0_player.posZ - dir[2] / 4;
        if (D_80142320_bossCtl.unk1 == 0xC) {
            sp->x = obj->x - ((dir[0] * 225) >> 10);
            sp->y = obj->y - 0x5F4;
            sp->z = obj->z - ((dir[2] * 225) >> 10);
            sp->tx = obj->x;
            sp->ty = obj->y - 0x12C;
            sp->tz = obj->z;
        } else {
            sp->y -= 0x978;
            sp->tx = (obj->x + D_800EC2A0_player.posX * 3) / 4;
            sp->ty += 0x960;
            sp->tz = (obj->z + D_800EC2A0_player.posZ * 3) / 4;
        }
    }
    if (D_800EC392_heldGadget == 3 && D_800E69D6_camSlingshotAim != 1) {
        func_8004AF98(cam);
    }
    Camera_EaseAt_80047578(cam, 8, 0x10, 8);
    Camera_EaseEye_80047484(cam, 8, 0x10, 8);
    return 1;
}
