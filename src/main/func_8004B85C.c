#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern u8 D_800E69A8;

// clears the follow camera's ground-probe counters unk34-unk37; called from 5 stage modules
void func_8004B85C(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8;
    p->unk34 = 0;
    p->unk36 = 0;
    p->unk35 = 0;
    p->unk37 = 0;
}
