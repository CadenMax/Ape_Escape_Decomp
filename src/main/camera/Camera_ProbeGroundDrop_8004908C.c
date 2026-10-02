#include "ctx.h"
#include "camera.h"

typedef struct Scratch8004908C {
    s16 eyeTargetX;                     // eye x target
    s16 eyeTargetY;                     // eye y target
    s16 eyeTargetZ;                     // eye z target
} Scratch8004908C;

extern s32 func_80030200(SVECTOR *arg0, SVECTOR *arg1);
extern s32 func_800303E0(s32 arg0);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Probes the ground between the eye and the focus (Ground_GetHeight at 1/1024 and 1/2048 of the way); a drop over 0x100 below the focus sets blockHold = 6, counts blockFrames and restores prevYaw (if restoreYaw), else counts clearFrames.
void Camera_ProbeGroundDrop_8004908C(CameraActor *cam, s32 restoreYaw) {
    SVECTOR dir;
    Scratch8004908C *sc;
    s32 step;
    s16 h1;
    s16 h2;

    sc = (Scratch8004908C *)0x1F800000;
    dir.vx = sc->eyeTargetX - cam->eye.vx;
    dir.vy = 0;
    dir.vz = sc->eyeTargetZ - cam->eye.vz;
    step = func_800303E0(func_80030200(&dir, &dir));
    if (step >= 0x41) {
        step = 0x40;
    }
    h1 = Ground_GetHeight_80043420(cam->eye.vx + ((dir.vx * step) >> 10), cam->eye.vy,
                            cam->eye.vz + ((dir.vz * step) >> 10));
    h2 = Ground_GetHeight_80043420(cam->eye.vx + ((dir.vx * step) >> 11), cam->eye.vy,
                            cam->eye.vz + ((dir.vz * step) >> 11));
    if (h1 < sc->eyeTargetY - 0x100 || h2 < sc->eyeTargetY - 0x100) {
        if (restoreYaw != 0 && cam->swingTimer == 0) {
            cam->yaw = cam->prevYaw;
        }
        cam->clearFrames = 0;
        if (cam->blockFrames < 0xFF) {
            cam->blockFrames++;
        }
        cam->blockHold = 6;
    } else {
        if (cam->blockHold == 0) {
            cam->blockFrames = 0;
        }
        if (cam->stillFrames == 0) {
            if (cam->clearFrames < 0xFF) {
                cam->clearFrames++;
            }
        }
    }
}
