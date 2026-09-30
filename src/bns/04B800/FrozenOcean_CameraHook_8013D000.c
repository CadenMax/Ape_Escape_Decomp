#include "ctx.h"
#include "player.h"

typedef struct MyActor {
    u8 pad0[0x24];
    u8 unk24[0x3C];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x18];
    u8 unk7E;
    u8 pad7F[0x4C];
    s8 unkCB;
} MyActor;

typedef struct UVec {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} UVec;

extern Player D_800EC2A0_player;

extern void Camera_GetAimPoint_8004B914(MyActor *, s32, UVec *);
extern void Camera_EaseAt_80047578(MyActor *, s32, s32, s32);
extern void func_80030200(SVECTOR *, SVECTOR *);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
extern void Camera_EaseEye_80047484(MyActor *, s32, s32, s32);

// Stage camera motion hook at 0x8013D000 (D_800AF220_camMotionHooks entries 1/4/5/6/10/12, run by Camera_CallMotionHook_8004D8A0 when a camera script sets motionHook): eases the target 0x190 above Spike and the eye 0x400 above him, behind the aim point (Camera_GetAimPoint_8004B914) rotated by 0x111.
void FrozenOcean_CameraHook_8013D000(MyActor *cam) {
    UVec *scratch = (UVec *)0x1F800000;
    UVec aim;
    SVECTOR dir;
    MATRIX mtx;

    scratch[2].vx = D_800EC2A0_player.posX;
    scratch[2].vy = D_800EC2A0_player.posY;
    scratch[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &aim);
    scratch[1].vx = scratch[2].vx;
    scratch[1].vy = scratch[2].vy - 0x190;
    scratch[1].vz = scratch[2].vz;
    Camera_EaseAt_80047578(cam, 0x10, 8, 0x10);
    dir.vy = 0;
    dir.vx = aim.vx - scratch[2].vx;
    dir.vz = aim.vz - scratch[2].vz;
    func_80030200(&dir, &dir);
    Matrix_Identity_8004639C(&mtx);
    func_800308B0(0x111, &mtx);
    func_800300D0(&mtx, &dir, &dir);
    scratch[0].vx = aim.vx - ((dir.vx * 0x39D) >> 11);
    scratch[0].vz = aim.vz - ((dir.vz * 0x39D) >> 11);
    scratch[0].vy = scratch[2].vy - 0x400;
    Camera_EaseEye_80047484(cam, 0x10, 0x10, 0x10);
}
