#include "ctx.h"
#include "camera.h"

typedef struct ScratchPad80047484 {
    s16 eyeTargetX;                     // eye x target (Camera_EaseEye eases eye.vx toward it)
    u16 eyeTargetY;                     // eye y target (Camera_EaseEye eases eye.vy toward it)
    u16 eyeTargetZ;                     // eye z target (Camera_EaseEye eases eye.vz toward it)
} ScratchPad80047484;

void Camera_EaseEye_80047484(CameraActor *cam, s32 nx, s32 ny, s32 nz) {
    ScratchPad80047484 *sp = (ScratchPad80047484 *)0x1F800000;

    cam->eye.vx = ((cam->eye.vx * (nx - 1)) + sp->eyeTargetX) / nx;
    cam->eye.vy = ((cam->eye.vy * (ny - 1)) + (s16)sp->eyeTargetY) / ny;
    cam->eye.vz = ((cam->eye.vz * (nz - 1)) + (s16)sp->eyeTargetZ) / nz;
}
