#include "ctx.h"
#include "player.h"
#include "pad.h"

typedef struct {
    s16 eyeTargetX;                     // eye x target
    s16 eyeTargetY;                     // eye y target
    s16 eyeTargetZ;                     // eye z target
    s16 unk6;
    s16 atTargetX;                      // look-at x target
    s16 atTargetY;                      // look-at y target
    s16 atTargetZ;                      // look-at z target
    s16 unkE;
    s16 focusX;                         // scratchpad focus x (Spike's position, y - 0x80)
    s16 focusY;                         // scratchpad focus y (Spike's position, y - 0x80)
    s16 focusZ;                         // scratchpad focus z (Spike's position, y - 0x80)
    s16 unk16;
    s32 pad18[23];
    s32 focusDirCross;                  // (focusDir.vx * n.vz - focusDir.vz * n.vx) / 4096, n = unit XZ vector from the eye to the focus (Camera_FocusFacing, also its return value)
} Scratch;

typedef struct {
    s32 pad0[14];
    s32 dist;                           // CameraActor.dist
    s32 unk3C;
    s32 yaw;                            // CameraActor.yaw
} Unk8004B61C;

extern Player D_800EC2A0_player;
extern s32 D_800E5538_padHeld;
extern Pad D_800E53E0_pad;

extern s32 Camera_FocusFacing_80047380(void *arg0);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Camera_EaseAt_80047578(void *, s32, s32, s32);
extern void Camera_EaseEye_80047484(void *, s32, s32, s32);

// Follow camera while Spike rides the boat (playerMode 3, kind-2 stage object): orbits him at dist -> 0x464, d-pad left/right or his facing turn it, up/down raise/lower; eases with Camera_EaseAt(8,8,8) / Camera_EaseEye(5,8,5)
void Camera_FollowBoat_8004B61C(Unk8004B61C *cam) {
    Scratch *sp = (Scratch *)0x1F800000;

    sp->focusX = D_800EC2A0_player.posX;
    sp->focusY = D_800EC2A0_player.posY - 0x80;
    sp->focusZ = D_800EC2A0_player.posZ;
    cam->dist = (cam->dist + 0x464) / 2;
    Camera_FocusFacing_80047380(cam);
    if ((D_800E5538_padHeld & 0xA000) == 0) {
        if (sp->focusDirCross < -0xB6) {
            cam->yaw = (cam->yaw + 0x1016) % 0x1000;
        } else if (sp->focusDirCross >= 0xB7) {
            cam->yaw = (cam->yaw + 0xFEA) % 0x1000;
        }
    } else {
        if (D_800E5538_padHeld & 0x8000) {
            cam->yaw = (cam->yaw + 0xFC8) % 0x1000;
        }
        if (D_800E5538_padHeld & 0x2000) {
            cam->yaw = (cam->yaw + 0x1038) % 0x1000;
        }
    }
    sp->atTargetX = sp->focusX;
    sp->atTargetY = sp->focusY;
    sp->atTargetZ = sp->focusZ;
    sp->eyeTargetX = sp->focusX + ((func_8002FC40(cam->yaw) * cam->dist) >> 12);
    sp->eyeTargetY = sp->focusY - 0x1E0;
    sp->eyeTargetZ = sp->focusZ + ((func_8002FB70(cam->yaw) * cam->dist) >> 12);
    if (D_800E53E0_pad.held & 0x4000) {
        sp->eyeTargetY += 0x180;
    }
    if (D_800E53E0_pad.held & 0x1000) {
        sp->eyeTargetY -= 0x200;
        sp->atTargetY += 0x100;
    }
    Camera_EaseAt_80047578(cam, 8, 8, 8);
    Camera_EaseEye_80047484(cam, 5, 8, 5);
}
