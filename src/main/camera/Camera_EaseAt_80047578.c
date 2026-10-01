#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    u8 pad[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Scratch;

void Camera_EaseAt_80047578(CameraActor *cam, s32 nx, s32 ny, s32 nz) {
    Scratch *p = (Scratch *)0x1F800000;

    cam->at.vx = ((cam->at.vx * (nx - 1)) + p->unk8) / nx;
    cam->at.vy = ((cam->at.vy * (ny - 1)) + p->unkA) / ny;
    cam->at.vz = ((cam->at.vz * (nz - 1)) + p->unkC) / nz;
}
