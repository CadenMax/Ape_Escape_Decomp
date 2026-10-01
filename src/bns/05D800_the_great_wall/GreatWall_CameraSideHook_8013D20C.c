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

void GreatWall_CameraSideHook_8013D20C(MyActor *arg0) {
    UVec *sp = (UVec *)0x1F800000;
    UVec pos;
    SVECTOR dir;
    MATRIX mtx;
    s32 radius;

    sp[2].vx = D_800EC2A0_player.posX;
    sp[2].vy = D_800EC2A0_player.posY;
    sp[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(arg0, 2, &pos);
    dir.vy = 0;
    dir.vx = sp[2].vz - pos.vz;
    dir.vz = pos.vx - sp[2].vx;
    func_80030200(&dir, &dir);
    Matrix_Identity_8004639C(&mtx);
    func_800308B0(0x5B, &mtx);
    func_800300D0(&mtx, &dir, &dir);
    radius = 0x514;
    sp[1].vy = sp[2].vy + 0x100;
    sp[0].vy = sp[2].vy - 0x3E8;
    sp[1].vx = sp[2].vx + ((dir.vx * radius) >> 12);
    sp[1].vz = sp[2].vz + ((dir.vz * radius) >> 12);
    sp[0].vx = sp[2].vx - ((dir.vx * radius) >> 12);
    sp[0].vz = sp[2].vz - ((dir.vz * radius) >> 12);
    Camera_EaseAt_80047578(arg0, 2, 0x10, 2);
    Camera_EaseEye_80047484(arg0, 2, 0x10, 2);
}
