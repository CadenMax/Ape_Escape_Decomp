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

// // Follow-camera hook: eases the camera target 0x190 above Spike and the eye 0x400 above him, behind the aim point (Camera_GetAimPoint_8004B914) rotated by 0x111. Nothing reaches it here: main calls the stage module's func_8013D000 only from Camera_UpdateFollow in rooms 0x48-0x4C (Camera_IsSpecterLandRide_8004A960) and from Cutscene_EndRoomFixup_8005BC30 in room 0x30.
void func_8013D000(MyActor *arg0) {
    UVec *sp = (UVec *)0x1F800000;
    UVec pos;
    SVECTOR vec;
    MATRIX mtx;

    sp[2].vx = D_800EC2A0_player.posX;
    sp[2].vy = D_800EC2A0_player.posY;
    sp[2].vz = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(arg0, 2, &pos);
    sp[1].vx = sp[2].vx;
    sp[1].vy = sp[2].vy - 0x190;
    sp[1].vz = sp[2].vz;
    Camera_EaseAt_80047578(arg0, 0x10, 8, 0x10);
    vec.vy = 0;
    vec.vx = pos.vx - sp[2].vx;
    vec.vz = pos.vz - sp[2].vz;
    func_80030200(&vec, &vec);
    Matrix_Identity_8004639C(&mtx);
    func_800308B0(0x111, &mtx);
    func_800300D0(&mtx, &vec, &vec);
    sp[0].vx = pos.vx - ((vec.vx * 0x39D) >> 11);
    sp[0].vz = pos.vz - ((vec.vz * 0x39D) >> 11);
    sp[0].vy = sp[2].vy - 0x400;
    Camera_EaseEye_80047484(arg0, 0x10, 0x10, 0x10);
}
