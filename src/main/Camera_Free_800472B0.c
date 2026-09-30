#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern CameraCtl D_800E6990_cameraCtl;

void Camera_Free_800472B0(s32 arg0) {
    CameraActor *p;

    p = &D_800B4E00_cameras[arg0];
    if (D_800E6990_cameraCtl.forced != 0) {
        D_800E6990_cameraCtl.forced = 0;
    }
    if (p->zoneIdx != 0xFF) {
        D_800E6990_cameraCtl.zones[p->zoneIdx].flags &= 0xFFF0;
    }
    D_800E6990_cameraCtl.camCount--;
    if ((u32)(p->type - 4) < 2U && D_800E6990_cameraCtl.zoneCam == arg0) {
        D_800E6990_cameraCtl.zoneCam = 0xFF;
        D_800E6990_cameraCtl.zoneDelay = 0;
        D_800E6990_cameraCtl.zone = 0xFF;
    }
    if (D_800E6990_cameraCtl.curIdx == arg0) {
        D_800E6990_cameraCtl.selIdx = arg0;
    }
    p->type = 0;
}
