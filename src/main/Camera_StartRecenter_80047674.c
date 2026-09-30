#include "ctx.h"
#include "camera.h"

extern s32 Camera_FocusFacing_80047380(CameraActor *arg0);

void Camera_StartRecenter_80047674(CameraActor *arg0) {
    Camera_FocusFacing_80047380(arg0);
    arg0->recenterTimer = 0x18;
    arg0->recenterYaw = arg0->yaw;
    arg0->recenterTo = arg0->facing;
}
