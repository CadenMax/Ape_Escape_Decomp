#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    u8 pad[8];
    s16 atTargetX;                      // look-at x target (Camera_EaseAt eases at.vx toward it)
    s16 atTargetY;                      // look-at y target (Camera_EaseAt eases at.vy toward it)
    s16 atTargetZ;                      // look-at z target (Camera_EaseAt eases at.vz toward it)
} Scratch;

void Camera_EaseAt_80047578(CameraActor *cam, s32 nx, s32 ny, s32 nz) {
    Scratch *p = (Scratch *)0x1F800000;

    cam->at.vx = ((cam->at.vx * (nx - 1)) + p->atTargetX) / nx;
    cam->at.vy = ((cam->at.vy * (ny - 1)) + p->atTargetY) / ny;
    cam->at.vz = ((cam->at.vz * (nz - 1)) + p->atTargetZ) / nz;
}
