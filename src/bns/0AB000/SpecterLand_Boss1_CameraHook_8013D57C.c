#include "ctx.h"
#include "player.h"

typedef struct {
    char pad0[0xC];
    s32 unkC;
    char pad10[0x1C];
    s32 unk2C;
} Actor;

typedef struct {
    char pad0[0x10];
    s32 unk10;
    char pad14[0x24];
    s16 unk38;
    u8 unk3A;
} StructB;

typedef struct {
    char pad0[0x24];
    VECTOR pos;
} Camera;

extern StructB D_801408C0_bossCtl;
extern Camera D_80140470_bossParts;
extern Player D_800EC2A0_player;

extern s32 func_800303E0(s32);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);

// // The camera sits at the boss and looks down at Spike, so the fight is seen through the boss's eyes; DrawHud / DrawReadout draw its targeting screen over it.
s32 SpecterLand_Boss1_CameraHook_8013D57C(Actor *arg0) {
    SVECTOR *p = (SVECTOR *)0x1F800000;
    Camera *obj = &D_80140470_bossParts;
    SVECTOR d;
    s32 dist;
    s32 h;

    if (D_801408C0_bossCtl.unk3A != 0) {
        return 0;
    }

    arg0->unk2C = (D_801408C0_bossCtl.unk10 << 12) / 360;

    p[2].vx = D_800EC2A0_player.posX;
    p[2].vy = D_800EC2A0_player.posY - 0x80;
    p[2].vz = D_800EC2A0_player.posZ;
    p[1].vx = D_800EC2A0_player.posX;
    p[1].vy = D_800EC2A0_player.posY - 0x80;
    p[1].vz = D_800EC2A0_player.posZ;

    d.vx = D_800EC2A0_player.posX - obj->pos.vx;
    d.vy = 0;
    d.vz = D_800EC2A0_player.posZ - obj->pos.vz;

    dist = func_800303E0(d.vx * d.vx + d.vz * d.vz);

    p[0].vx = obj->pos.vx;
    h = dist / 8 + 0x280;
    p[0].vy = obj->pos.vy - h;
    if (p[0].vy > obj->pos.vy - 0x280) {
        p[0].vy = obj->pos.vy - 0x280;
    }
    p[0].vz = obj->pos.vz;

    Camera_EaseAt_80047578(arg0, 0x10, 0x10, 0x10);
    Camera_EaseEye_80047484(arg0, 8, 0x10, 8);
    D_801408C0_bossCtl.unk38 = arg0->unkC + 0x3690;
    return 1;
}
