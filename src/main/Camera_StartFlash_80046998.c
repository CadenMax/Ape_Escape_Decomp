#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_StartFlash_80046998(u8 arg0, u8 arg1, u8 arg2) {
    D_800E6990_cameraCtl.flashCount = arg0;
    D_800E6990_cameraCtl.flashLevel = arg1;
    D_800E6990_cameraCtl.flashStep = arg2;
}
