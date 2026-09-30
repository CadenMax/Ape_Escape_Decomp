#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_ExitLook_80048450(void) {
    if (D_800E6990_cameraCtl.lookMode == 1) {
        D_800E6990_cameraCtl.lookMode = 0;
    }
}
