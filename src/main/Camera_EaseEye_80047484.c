#include "ctx.h"
#include "camera.h"

typedef struct ScratchPad80047484 {
    s16 unk0;
    u16 unk2;
    u16 unk4;
} ScratchPad80047484;

void Camera_EaseEye_80047484(CameraActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ScratchPad80047484 *sp = (ScratchPad80047484 *)0x1F800000;

    arg0->eye.vx = ((arg0->eye.vx * (arg1 - 1)) + sp->unk0) / arg1;
    arg0->eye.vy = ((arg0->eye.vy * (arg2 - 1)) + (s16)sp->unk2) / arg2;
    arg0->eye.vz = ((arg0->eye.vz * (arg3 - 1)) + (s16)sp->unk4) / arg3;
}
