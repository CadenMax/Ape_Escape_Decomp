#include "ctx.h"
#include "camera.h"
#include "player.h"

typedef struct Obj {
    s8 pad0[0xA]; // 0x000
    s16 eyeX;                           // 0x0A CameraActor.eye.vx
    s16 unkC; // 0x00C
    s16 eyeZ;                           // 0x0E CameraActor.eye.vz
    s16 unk10; // 0x010
    s8 pad12[2]; // 0x012
    s32 unk14; // 0x014
    s32 unk18; // 0x018
    s32 unk1C; // 0x01C
    s32 unk20; // 0x020
    s32 unk24; // 0x024
    s32 unk28; // 0x028
    s32 unk2C; // 0x02C
    s32 unk30; // 0x030
} Obj;

typedef struct ScratchPad {
    u16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484)
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u8 pad06[2]; // 0x06
    u16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578)
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u8 pad0E[2]; // 0x0E
    u16 focusX;                         // focus x
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
    u8 pad16[0x48 - 0x16]; // 0x16
    u16 eyeToFocusX;                    // eye-to-focus vector x (focus - eye, y 0), normalized in place by VectorNormalSS
    u16 eyeToFocusY;                    // see eyeToFocusX (set 0)
    u16 eyeToFocusZ;                    // see eyeToFocusX; eyeTargetZ = focusZ - eyeToFocusZ / 3
} ScratchPad;

extern void Camera_GetAimPoint_8004B914(Obj *, s32, SVECTOR *);
extern void Camera_EaseAt_80047578(Obj *, s32, s32, s32);
extern void VectorNormalSS(u16 *, u16 *);
extern void Camera_EaseEye_80047484(Obj *, s32, s32, s32);
extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;

#define SP ((ScratchPad *)0x1F800000)

// Camera motion hook D_800AF220_camMotionHooks[7]: the same C as PrimitiveBeach_CameraHook_8013D000.
// at = Spike with y - 0x100; eye target x = 7/8 of the way from Spike to Camera_GetAimPoint point 2,
// y = that point's y - the zone box half height, z = Spike z - (unit eye-to-Spike XZ vector).z / 3.
void BuzzAttack_CameraHook_8013D5C4(Obj *cam) {
    SVECTOR aim;

    SP->focusX = D_800EC2A0_player.posX;
    SP->focusY = D_800EC2A0_player.posY;
    SP->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, &aim);
    aim.vy += D_800E6980_camZoneBox.half.vy;
    SP->atTargetX = SP->focusX;
    SP->atTargetY = D_800EC2A0_player.posY - 0x100;
    SP->atTargetZ = SP->focusZ;
    Camera_EaseAt_80047578(cam, 6, 6, 6);
    SP->eyeTargetX = (aim.vx * 7 + (s16) SP->focusX) / 8;
    SP->eyeTargetY = aim.vy - D_800E6980_camZoneBox.half.vy * 2;
    SP->eyeToFocusX = SP->focusX - cam->eyeX;
    SP->eyeToFocusY = 0;
    SP->eyeToFocusZ = SP->focusZ - cam->eyeZ;
    VectorNormalSS(&SP->eyeToFocusX, &SP->eyeToFocusX);
    SP->eyeTargetZ = SP->focusZ - (s16) SP->eyeToFocusZ / 3;
    Camera_EaseEye_80047484(cam, 6, 6, 6);
}
