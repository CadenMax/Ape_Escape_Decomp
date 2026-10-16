#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void Screen_Darken_800469B0(s32 arg0);

void Camera_UpdateDarkenFade_80046A98(void) {
    if (D_800E6990_cameraCtl.darkenCount != 0) {
        D_800E6990_cameraCtl.darkenCount--;
        Screen_Darken_800469B0(D_800E6990_cameraCtl.darkenLevel);
        D_800E6990_cameraCtl.darkenLevel += D_800E6990_cameraCtl.darkenStep;
    }
}
