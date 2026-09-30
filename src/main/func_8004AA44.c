#include "ctx.h"
#include "camera.h"

extern u8 D_800E69A8;
extern CameraActor *D_800B4E00_cameras;

void func_8004AA44(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8;
    p->unk81 = 1;
}
