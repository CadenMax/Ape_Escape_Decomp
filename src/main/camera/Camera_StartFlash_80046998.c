#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_StartFlash_80046998(u8 count, u8 level, u8 step) {
    D_800E6990_cameraCtl.flashCount = count;
    D_800E6990_cameraCtl.flashLevel = level;
    D_800E6990_cameraCtl.flashStep = step;
}
