#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_SetZonePersistent_8004BD74(s32 zone) {
    // >= lets zone == zoneCount through (one past the last zone)
    if ((s32) D_800E6990_cameraCtl.zoneCount >= zone) {
        D_800E6990_cameraCtl.zones[zone].flags |= 0x6000;
    }
}
