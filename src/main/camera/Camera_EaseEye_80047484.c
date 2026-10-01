#include "ctx.h"
#include "camera.h"

typedef struct ScratchPad80047484 {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} ScratchPad80047484;

void Camera_EaseEye_80047484(CameraActor *cam, s32 nx, s32 ny, s32 nz) {
    ScratchPad80047484 *sp = (ScratchPad80047484 *)0x1F800000;

    cam->eye.vx = ((cam->eye.vx * (nx - 1)) + sp->unk0) / nx;
    cam->eye.vy = ((cam->eye.vy * (ny - 1)) + (s16)sp->unk2) / ny;
    cam->eye.vz = ((cam->eye.vz * (nz - 1)) + (s16)sp->unk4) / nz;
}
