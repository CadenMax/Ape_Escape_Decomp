#include "ctx.h"
#include "camera.h"

extern u8 D_800E69A8;
extern CameraActor *D_800B4E00_cameras;

// sets the follow camera's unk81 = 1 (Gadget_Switch); with unk81 the RC-car camera turns the focus direction toward the car
void func_8004AA44(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8;
    p->rcAim = 1;
}
