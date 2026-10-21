#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_SetAllZonesPersistent_8004BD2C(void) {
    s32 i;
    CameraZone *p;

    p = D_800E6990_cameraCtl.zones;
    i = 0;

    if (D_800E6990_cameraCtl.zoneCount != 0) {
        do {
            i += 1;
            p->flags |= 0x6000;
            p++;
        } while (i < (s32) D_800E6990_cameraCtl.zoneCount);
    }
}
