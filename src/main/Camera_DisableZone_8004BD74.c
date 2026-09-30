#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_DisableZone_8004BD74(s32 arg0) {
    if ((s32) D_800E6990_cameraCtl.zoneCount >= arg0) {
        D_800E6990_cameraCtl.zones[arg0].flags |= 0x6000;
    }
}
