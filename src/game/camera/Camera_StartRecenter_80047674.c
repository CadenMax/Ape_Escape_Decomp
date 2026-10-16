#include "ctx.h"
#include "camera.h"

extern s32 Camera_FocusFacing_80047380(CameraActor *arg0);

void Camera_StartRecenter_80047674(CameraActor *cam) {
    Camera_FocusFacing_80047380(cam);
    cam->recenterTimer = 0x18;
    cam->recenterYaw = cam->yaw;
    cam->recenterTo = cam->behindYaw;
}
