#include "ctx.h"
#include "camera.h"

extern u8 D_800E69A8_camFollowCam;
extern CameraActor *D_800B4E00_cameras;

// // Sets the follow camera's rcAim = 1 (Gadget_Switch): the RC-car camera turns focusDir toward the car.
void Camera_AimAtRCCar_8004AA44(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8_camFollowCam;
    p->rcAim = 1;
}
