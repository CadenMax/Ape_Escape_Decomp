// camera_follow_tail.c: the tail of the follow camera's original file (camera_follow.c): the current
// camera's look-at point, the forced follow flag, the vehicle camera hooks, the boat follow camera and the
// follow timers' reset, 0x8004B56C-0x8004B898, Camera_GetCurrentAt .. Camera_ClearFollowTimers in address
// order. The link layout shows one original file from Camera_TrackFocus at 0x80048DF0 to here (nop padding
// on both sides: 3 words after Camera_PlaceBehindSpike, 2 before Camera_GetAimDir at 0x8004B8A0, no
// boundary in between); it is split in two only because no single assembler setting of this build
// reproduces both halves: Camera_FollowStep and Camera_FollowAimRCCar need GNU as (its divide trap
// without a nop after mflo), Camera_GetCurrentAt needs MASPSX (no store moved into the return's delay slot).
// Both halves use the same compiler flags (2.8.1 -O2 -G0 -mhard-float).
#include "ctx.h"
#include "player.h"
#include "pad.h"
#include "camera.h"
#include "game.h"

// CameraActor.at as Camera_GetCurrentAt_8004B56C copies it: two unaligned words.
typedef struct {
    s32 x;
    s32 y;
} __attribute__((packed)) AtWords;

// A vehicle camera hook of the stage modules (D_80141390_specterFactoryTankCams, D_8014440C_tvTowerTankCams).
typedef void (*VehicleCamFn)(int);

// The camera's scratchpad work area (0x1F800000) as the boat camera reads it.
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
} BoatScratch;

extern void *D_800E6998_camCur;
extern u8 D_800E69D2_camForceFollow;
extern Game D_800EC410_game;
extern VehicleCamFn D_80141390_specterFactoryTankCams[];
extern VehicleCamFn D_8014440C_tvTowerTankCams[];
extern Player D_800EC2A0_player;
extern s32 D_800E5538_padHeld;
extern Pad D_800E53E0_pad;
extern CameraActor *D_800B4E00_cameras;
extern u8 D_800E69A8_camFollowCam;

extern s32 Camera_FocusFacing_80047380(CameraActor *);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Camera_EaseAt_80047578(CameraActor *, s32, s32, s32);
extern void Camera_EaseEye_80047484(CameraActor *, s32, s32, s32);

void Camera_GetCurrentAt_8004B56C(AtWords *out) {
    AtWords *src = (AtWords *)((u8 *)D_800E6998_camCur + 0x12);
    *out = *src;
}

void Camera_ForceFollow_8004B5A0(void) {
    D_800E69D2_camForceFollow = 1;
}

// playerMode 1 (riding the kind-1 vehicle) camera: calls D_80141390_specterFactoryTankCams[idx] (room 0x38) or D_8014440C_tvTowerTankCams[idx] (room 0x42), the bns 078000 / 082800 modules' tables, with arg.
// Callers pass only idx and arg: tbl is never passed, so in any other room the call goes through whatever a2 holds.
void Camera_CallVehicleHook_8004B5B0(int idx, int arg, VehicleCamFn *tbl) {
    if (D_800EC410_game.room == 0x38) {
        tbl = D_80141390_specterFactoryTankCams;
    } else if (D_800EC410_game.room == 0x42) {
        tbl = D_8014440C_tvTowerTankCams;
    }

    tbl[idx](arg);
}

// Follow camera while Spike rides the boat (playerMode 3, kind-2 vehicle): orbits him at dist -> 0x464, d-pad left/right or his facing turn it, up/down raise/lower; eases with Camera_EaseAt(8,8,8) / Camera_EaseEye(5,8,5)
void Camera_FollowBoat_8004B61C(CameraActor *cam) {
    BoatScratch *sp = (BoatScratch *)0x1F800000;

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
    sp->eyeTargetX = sp->focusX + ((rcos(cam->yaw) * cam->dist) >> 12);
    sp->eyeTargetY = sp->focusY - 0x1E0;
    sp->eyeTargetZ = sp->focusZ + ((rsin(cam->yaw) * cam->dist) >> 12);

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

// Clears the follow camera's (D_800E69A8_camFollowCam) follow timers swingTimer/blockHold/blockFrames/clearFrames (0x34-0x37); called by the boat and tank Ridden callbacks when Spike gets off
void Camera_ClearFollowTimers_8004B85C(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8_camFollowCam;
    p->swingTimer = 0;
    p->blockFrames = 0;
    p->blockHold = 0;
    p->clearFrames = 0;
}
