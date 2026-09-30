#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void Sound_PlaySE_800878D0(s32);

void Camera_EndSlingshotAim_8004B530(void) {
    if (D_800E6990_cameraCtl.slingshotAim != 0) {
        D_800E6990_cameraCtl.slingshotAim = 0;
        Sound_PlaySE_800878D0(5);
    }
}
