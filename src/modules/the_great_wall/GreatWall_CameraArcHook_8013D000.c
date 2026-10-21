#include "ctx.h"
#include "camera.h"
#include "player.h"

typedef struct SPad {
    u16 eyeTargetX;                     // eye target x (Camera_EaseEye_80047484 reads scratchpad +0)
    u16 eyeTargetY;                     // eye target y
    u16 eyeTargetZ;                     // eye target z
    u16 unk6;
    u16 atTargetX;                      // look-at target x (Camera_EaseAt_80047578 reads scratchpad +8)
    u16 atTargetY;                      // look-at target y
    u16 atTargetZ;                      // look-at target z
    u16 unkE;
    u16 focusX;                         // focus x (scratchpad +0x10 block)
    u16 focusY;                         // focus y
    u16 focusZ;                         // focus z
} SPad;

extern Player D_800EC2A0_player;
extern CamZoneBox D_800E6980_camZoneBox;
extern void Camera_GetAimPoint_8004B914(s32, s32, u16 *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Camera_EaseAt_80047578(s32, s32, s32, s32);
extern void Camera_EaseEye_80047484(s32, s32, s32, s32);

// Camera motion hook through D_800AF220_camMotionHooks[1/4/5/6/10/12]; the same address is a different function in other modules (e.g. PrimitiveBeach_CameraHook_8013D000).
void GreatWall_CameraArcHook_8013D000(s32 cam) {
    SPad *sp = (SPad *)0x1F800000;
    u16 aim[3];
    s32 angle;
    s32 ofs;
    s32 max;

    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY;
    sp->focusZ = D_800EC2A0_player.posZ;
    Camera_GetAimPoint_8004B914(cam, 2, aim);
    ofs = (D_800E6980_camZoneBox.centre.vx - (s16)sp->focusX) + D_800E6980_camZoneBox.half.vx;
    max = D_800E6980_camZoneBox.half.vx * 2;
    aim[1] += D_800E6980_camZoneBox.half.vy;

    if (max < ofs) {
        ofs = max - 1;
    } else if (ofs < 0) {
        ofs = 0;
    }

    angle = (ofs << 11) / (D_800E6980_camZoneBox.half.vx * 2);
    // the arc look-at X/Z are overwritten by the player position on the next two lines
    sp->atTargetX = aim[0] + ((rcos(angle) * D_800E6980_camZoneBox.half.vx) / 8 >> 12);
    sp->atTargetZ = aim[2] - ((rsin(angle) * D_800E6980_camZoneBox.half.vz) / 8 >> 12);
    sp->atTargetX = D_800EC2A0_player.posX;
    sp->atTargetZ = D_800EC2A0_player.posZ;
    sp->atTargetY = aim[1] - 0x1EA;
    Camera_EaseAt_80047578(cam, 4, 4, 4);
    sp->eyeTargetX = aim[0] + ((rcos(angle) * D_800E6980_camZoneBox.half.vx) >> 12);
    sp->eyeTargetZ = aim[2] - ((rsin(angle) * D_800E6980_camZoneBox.half.vz) >> 12);
    sp->eyeTargetY = aim[1] - 0x400;
    Camera_EaseEye_80047484(cam, 4, 4, 4);
}
