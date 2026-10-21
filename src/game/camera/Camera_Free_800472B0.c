#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern CameraCtl D_800E6990_cameraCtl;

void Camera_Free_800472B0(s32 idx) {
    CameraActor *cam;

    cam = &D_800B4E00_cameras[idx];

    if (D_800E6990_cameraCtl.forced != 0) {
        D_800E6990_cameraCtl.forced = 0;
    }

    if (cam->zoneIdx != 0xFF) {
        D_800E6990_cameraCtl.zones[cam->zoneIdx].flags &= 0xFFF0;
    }

    D_800E6990_cameraCtl.camCount--;

    if ((u32)(cam->type - 4) < 2U && D_800E6990_cameraCtl.scriptCam == idx) {
        D_800E6990_cameraCtl.scriptCam = 0xFF;
        D_800E6990_cameraCtl.zoneDelay = 0;
        D_800E6990_cameraCtl.zone = 0xFF;
    }

    if (D_800E6990_cameraCtl.curIdx == idx) {
        D_800E6990_cameraCtl.selIdx = idx;
    }

    cam->type = 0;
}
