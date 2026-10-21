#include "ctx.h"
#include "room53boss.h"
#include "player.h"

typedef struct {
    char pad0[0xC];
    s32 eyeY;                           // CameraActor.eye.vy (read as a word; only the low half reaches the s16 eyeOfs)
    char pad10[0x1C];
    s32 roll;                           // CameraActor.roll (bossCtl.roll degrees * 4096 / 360)
} Actor;

extern Room53BossCtl D_801408C0_bossCtl;
extern Room53BossPart D_80140470_bossParts;
extern Player D_800EC2A0_player;

extern s32 SquareRoot0(s32);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);

// Off (returns 0) while dormant. Otherwise the eye target is boss part 0 raised by Spike's XZ distance / 8 + 0x280 and the look-at target is Spike (y - 0x80), so the camera looks down at Spike from above the boss; DrawHud / DrawReadout draw a screen overlay on top. The camera roll follows bossCtl.roll.
s32 SpecterLand_Room53Boss_CameraHook_8013D57C(Actor *cam) {
    SVECTOR *p = (SVECTOR *)0x1F800000;
    Room53BossPart *obj = &D_80140470_bossParts;
    SVECTOR d;
    s32 dist;
    s32 h;

    if (D_801408C0_bossCtl.dormant != 0) {
        return 0;
    }

    cam->roll = (D_801408C0_bossCtl.roll << 12) / 360;

    p[2].vx = D_800EC2A0_player.posX;
    p[2].vy = D_800EC2A0_player.posY - 0x80;
    p[2].vz = D_800EC2A0_player.posZ;
    p[1].vx = D_800EC2A0_player.posX;
    p[1].vy = D_800EC2A0_player.posY - 0x80;
    p[1].vz = D_800EC2A0_player.posZ;

    d.vx = D_800EC2A0_player.posX - obj->posX;
    d.vy = 0;
    d.vz = D_800EC2A0_player.posZ - obj->posZ;

    dist = SquareRoot0(d.vx * d.vx + d.vz * d.vz);

    p[0].vx = obj->posX;
    h = dist / 8 + 0x280;
    p[0].vy = obj->posY - h;
    if (p[0].vy > obj->posY - 0x280) {
        p[0].vy = obj->posY - 0x280;
    }

    p[0].vz = obj->posZ;

    Camera_EaseAt_80047578(cam, 0x10, 0x10, 0x10);
    Camera_EaseEye_80047484(cam, 8, 0x10, 8);
    D_801408C0_bossCtl.eyeOfs = cam->eyeY + 0x3690;
    return 1;
}
