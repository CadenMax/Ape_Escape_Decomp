#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void Screen_Darken_800469B0(s32 arg0);

void Camera_UpdateFlash_80046A98(void) {
    if (D_800E6990_cameraCtl.flashCount != 0) {
        D_800E6990_cameraCtl.flashCount--;
        Screen_Darken_800469B0(D_800E6990_cameraCtl.flashLevel);
        D_800E6990_cameraCtl.flashLevel += D_800E6990_cameraCtl.flashStep;
    }
}
