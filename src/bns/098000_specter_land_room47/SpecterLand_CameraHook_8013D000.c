#include "ctx.h"
#include "camera.h"

typedef struct Actor {
    s8 pad0[0xA];
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Actor;

typedef struct Scratch {
    s16 eyeTargetX;                     // camera scratchpad eyeTargetX
    s16 eyeTargetY;                     // camera scratchpad eyeTargetY
    s16 eyeTargetZ;                     // camera scratchpad eyeTargetZ
    s16 unk6;
    s16 atTargetX;                      // camera scratchpad atTargetX
    s16 atTargetY;                      // camera scratchpad atTargetY
    s16 atTargetZ;                      // camera scratchpad atTargetZ
    s16 unkE;
    u16 focusX;                         // camera scratchpad focusX
    u16 focusY;                         // camera scratchpad focusY
    u16 focusZ;                         // camera scratchpad focusZ
} Scratch;

extern CameraCtl D_800E6990_cameraCtl;

extern void Camera_GetAimPoint_8004B914(Actor *, s32, SVECTOR *);
extern s32 func_80030200(SVECTOR *, SVECTOR *);
extern void Camera_EaseAt_80047578(Actor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(Actor *, s32, s32, s32);
extern void Matrix_Identity_8004639C(MATRIX *);
extern void func_800308B0(s32, MATRIX *);
extern void func_800300D0(MATRIX *, SVECTOR *, SVECTOR *);
// Camera motion hook (D_800AF220_camMotionHooks entries 1/4/5/6/10/12): near the zone point it forces the follow camera with eye y -0xD2 and distance 0x5E0, otherwise it frames the point from 0x12E0 away.
void SpecterLand_CameraHook_8013D000(Actor *actor) {
    Scratch *sc = (Scratch *)0x1F800000;
    SVECTOR pos;
    SVECTOR d;
    MATRIX m;
    s32 k;

    Camera_GetAimPoint_8004B914(actor, 2, &pos);
    d.vy = 0;
    d.vx = pos.vx - sc->focusX;
    d.vz = pos.vz - sc->focusZ;
    if (func_80030200(&d, &d) < 0x640000) {
        D_800E6990_cameraCtl.forceFollow = 1;
        D_800E6990_cameraCtl.eyeYOverride = -0xD2;
        D_800E6990_cameraCtl.useEyeY = 1;
        D_800E6990_cameraCtl.useDist = 1;
        D_800E6990_cameraCtl.distOverride = 0x5E0;
    } else {
        D_800E6990_cameraCtl.forceFollow = 0;
        D_800E6990_cameraCtl.useEyeY = 0;
        D_800E6990_cameraCtl.useDist = 0;
        sc->atTargetX = sc->focusX;
        sc->atTargetY = sc->focusY + 0x1E;
        sc->atTargetZ = sc->focusZ;
        Camera_EaseAt_80047578(actor, 2, 0x14, 2);
        // do/while(0): keeps &m and the later 0x12E0 in the same register (s0); needed for the byte match
        do { k = (s32)&m; } while (0);
        Matrix_Identity_8004639C((MATRIX *)k);
        func_800308B0(0x2D, (MATRIX *)k);
        func_800300D0((MATRIX *)k, &d, &d);
        k = 0x12E0;
        sc->eyeTargetY = sc->atTargetY - 0x348;
        sc->eyeTargetX = pos.vx - ((d.vx * k) >> 12);
        sc->eyeTargetZ = pos.vz - ((d.vz * k) >> 12);
        Camera_EaseEye_80047484(actor, 2, 0x20, 2);
    }
}
