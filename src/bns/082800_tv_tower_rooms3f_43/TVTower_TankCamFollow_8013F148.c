#include "ctx.h"

typedef struct Entity {
    u8 pad0[0xC];
    u16 eyeY;                           // 0x0C CameraActor.eye.vy
    u8 padE[0x32 - 0xE];
    s8 recenterTimer;                   // 0x32 CameraActor.recenterTimer
    s8 unk33;
    s8 swingTimer;                      // 0x34 CameraActor.swingTimer
    u8 pad35[3];
    s32 dist;                           // 0x38 CameraActor.dist
    s32 unk3C;
    s32 yaw;                            // 0x40 CameraActor.yaw
    s32 prevYaw;                        // 0x44 CameraActor.prevYaw
    s32 facing;                         // 0x48 CameraActor.facing
    s32 yawDiff;                        // 0x4C CameraActor.yawDiff
    u8 pad50[0x6C - 0x50];
    u16 padEyeY;                        // 0x6C CameraActor.padEyeY
} Entity;

typedef struct MyVec {
    s16 vx, vy, vz, pad;
} MyVec;

typedef struct Spad {
    u16 eyeTargetX;                     // eye target x: Camera_EaseEye_80047484 eases the eye toward scratchpad +0/+2/+4
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk6;
    u16 atTargetX;                      // look-at target x: Camera_EaseAt_80047578 eases the look-at toward scratchpad +8/+A/+C
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unkE;
    u16 focusX;                         // focus x (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusY;                         // focus y (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusZ;                         // focus z (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u8 pad16[0x40 - 0x16];
    vu16 focusDirX;                     // focus direction x (scratchpad +0x40; Camera_TrackFocus copies it to prevFocusDir)
    vu16 unk42;
    vu16 focusDirZ;                     // focus direction z (scratchpad +0x40; Camera_TrackFocus copies it to prevFocusDir)
} Spad;

extern void Camera_TrackFocus_80048DF0(Entity *);
extern void Camera_ReadDpad_8004925C(Entity *);
extern u32 D_800E5538_padHeld;
extern u8 D_800EC300_playerDir[];
extern void Matrix_FromDirUp_80014AA4(void *, void *, MATRIX *, s32);
extern void func_800300D0(MATRIX *, MyVec *, MyVec *);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(Entity *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Entity *, s32, s32, s32);
extern void Camera_KeepEyeAboveGround_80048F8C(Entity *);

void TVTower_TankCamFollow_8013F148(Entity *a) {
    MyVec vec;
    MATRIX mtx;
    Spad *sp = (Spad *)0x1F800000;
    s32 x;
    s32 y;
    s32 t;
    s32 d;

    Camera_TrackFocus_80048DF0(a);
    a->dist = (a->dist * 3 + 0x400) / 4;
    Camera_ReadDpad_8004925C(a);
    if (!(D_800E5538_padHeld & 0xA000)) {
        a->yawDiff = (a->yawDiff * 3) / 4;
    }
    d = a->yawDiff + 0x1000;
    a->yaw = (a->facing + d) % 0x1000;
    a->swingTimer = 0;
    a->recenterTimer = 0;
    Matrix_FromDirUp_80014AA4(D_800EC300_playerDir, D_800EC300_playerDir + 8, &mtx, 0);
    vec.vx = 0;
    vec.vy = 0;
    vec.vz = -a->dist;
    func_800300D0(&mtx, &vec, &vec);
    x = (s16)sp->focusDirX / 16;
    y = (s16)sp->focusDirZ;
    sp->atTargetX = sp->focusX + x;
    sp->atTargetY = sp->focusY + (vec.vy - 0x3C);
    sp->atTargetZ = sp->focusZ + y / 16;
    t = func_8002FC40(a->yaw) * a->dist;
    sp->eyeTargetY = sp->focusY - (vec.vy + 0x140);
    sp->eyeTargetX = sp->atTargetX + (t >> 12);
    sp->eyeTargetZ = sp->atTargetZ + ((func_8002FB70(a->yaw) * a->dist) >> 12);
    Camera_EaseAt_80047578(a, 2, 8, 2);
    Camera_EaseEye_80047484(a, 2, 4, 2);
    a->eyeY += a->padEyeY;
    Camera_KeepEyeAboveGround_80048F8C(a);
    a->prevYaw = a->yaw;
}
