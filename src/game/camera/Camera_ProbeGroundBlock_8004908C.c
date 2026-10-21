#include "ctx.h"
#include "camera.h"

typedef struct Scratch8004908C {
    s16 eyeTargetX;                     // eye x target
    s16 eyeTargetY;                     // eye y target
    s16 eyeTargetZ;                     // eye z target
} Scratch8004908C;

extern s32 VectorNormalSS(SVECTOR *arg0, SVECTOR *arg1);
extern s32 SquareRoot0(s32 arg0);
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Probes the ground from the eye toward the scratchpad eye target (Ground_GetHeight at (dir*step)>>10 and >>11, dir normalised, step = distance capped at 0x40: at most 0x100 and 0x80 units out); ground rising more than 0x100 above the eye target (y grows down) sets blockHold = 6, clears clearFrames, counts blockFrames and restores prevYaw (if restoreYaw and swingTimer is 0); else clears blockFrames once blockHold is 0 and counts clearFrames while stillFrames is 0.
void Camera_ProbeGroundBlock_8004908C(CameraActor *cam, s32 restoreYaw) {
    SVECTOR dir;
    Scratch8004908C *sc;
    s32 step;
    s16 h1;
    s16 h2;

    sc = (Scratch8004908C *)0x1F800000;
    dir.vx = sc->eyeTargetX - cam->eye.vx;
    dir.vy = 0;
    dir.vz = sc->eyeTargetZ - cam->eye.vz;
    step = SquareRoot0(VectorNormalSS(&dir, &dir));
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
