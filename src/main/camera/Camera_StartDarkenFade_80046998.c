#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_StartDarkenFade_80046998(u8 count, u8 level, u8 step) {
    D_800E6990_cameraCtl.darkenCount = count;
    D_800E6990_cameraCtl.darkenLevel = level;
    D_800E6990_cameraCtl.darkenStep = step;
}
