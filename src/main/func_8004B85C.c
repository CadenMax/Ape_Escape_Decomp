#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern u8 D_800E69A8;

// clears the follow camera's ground-probe counters unk34-unk37; called from 5 stage modules
void func_8004B85C(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8;
    p->swingTimer = 0;
    p->blockFrames = 0;
    p->blockHold = 0;
    p->clearFrames = 0;
}
