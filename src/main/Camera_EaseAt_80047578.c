#include "ctx.h"
#include "camera.h"

typedef struct Scratch {
    u8 pad[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Scratch;

void Camera_EaseAt_80047578(CameraActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Scratch *p = (Scratch *)0x1F800000;

    arg0->at.vx = ((arg0->at.vx * (arg1 - 1)) + p->unk8) / arg1;
    arg0->at.vy = ((arg0->at.vy * (arg2 - 1)) + p->unkA) / arg2;
    arg0->at.vz = ((arg0->at.vz * (arg3 - 1)) + p->unkC) / arg3;
}
