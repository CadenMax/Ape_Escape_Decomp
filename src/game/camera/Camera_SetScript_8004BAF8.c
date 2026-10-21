#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern CameraCtl D_800E6990_cameraCtl;

void Camera_SetScript_8004BAF8(s32 idx, s32 id, s8 mode, s32 fromData) {
    CameraActor *cam;
    s32 addr;

    cam = &D_800B4E00_cameras[idx];
    cam->zoneMode = mode;
    cam->duration = 0;
    cam->timer = 0;

    if (fromData == 0) {
        addr = D_800E6990_cameraCtl.tblBase + D_800E6990_cameraCtl.tblList[id].offset;
    } else {
        addr = (s32)D_800E6990_cameraCtl.dataBase + D_800E6990_cameraCtl.dataList[id].offset;
    }

    cam->script = (s16 *)addr;
}
