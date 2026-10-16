#include "ctx.h"
#include "player.h"

typedef struct ScratchPad {
    u16 eyeTargetX;                     // eye target x: Camera_EaseEye_80047484 eases the eye toward scratchpad +0/+2/+4
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk06;
    u16 atTargetX;                      // look-at target x: Camera_EaseAt_80047578 eases the look-at toward scratchpad +8/+A/+C
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unk0E;
    u16 focusX;                         // focus x (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusY;                         // focus y (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
    u16 focusZ;                         // focus z (scratchpad +0x10 block; Camera_TrackFocus_80048DF0 compares +0x10/+0x14 with lastFocusX/Z)
} ScratchPad;

typedef struct LocalVec {
    s16 x;
    u16 y;
    s16 z;
} LocalVec;

extern Player D_800EC2A0_player;
extern u16 D_800E698A_camZoneHalfY;

extern void Camera_GetAimPoint_8004B914(s32, s32, LocalVec *);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Stage camera motion hook (D_800AF220_camMotionHooks entry 9 = 0x8013F37C): at = midpoint of Spike and the camera aim point in x/z, 0x190 above Spike; eye 0x800 to Spike's +x, 3/4 of the way from Spike to the aim point in z, another 0x190 up.
void TVTower_CameraHook_8013F37C(s32 cam) {
    ScratchPad *sp;
    LocalVec vec;

    sp = (ScratchPad *)0x1F800000;
    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY;
    sp->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &vec);
    vec.y += D_800E698A_camZoneHalfY;
    sp->atTargetX = (vec.x + (s16)sp->focusX) / 2;
    sp->atTargetY = D_800EC2A0_player.posY - 0x190;
    sp->atTargetZ = (vec.z + (s16)sp->focusZ) / 2;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    sp->eyeTargetX = sp->focusX + 0x800;
    sp->eyeTargetZ = (vec.z * 3 + (s16)sp->focusZ) / 4;
    sp->eyeTargetY = sp->atTargetY - 0x190;
    Camera_EaseEye_80047484(cam, 6, 2, 6);
}
