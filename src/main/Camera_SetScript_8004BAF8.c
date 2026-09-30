#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern CameraCtl D_800E6990_cameraCtl;

void Camera_SetScript_8004BAF8(s32 arg0, s32 arg1, s8 arg2, s32 arg3) {
    CameraActor *p;
    s32 var;

    p = &D_800B4E00_cameras[arg0];
    p->zoneMode = arg2;
    p->duration = 0;
    p->timer = 0;
    if (arg3 == 0) {
        var = D_800E6990_cameraCtl.tblBase + D_800E6990_cameraCtl.tblList[arg1].offset;
    } else {
        var = (s32)D_800E6990_cameraCtl.dataBase + D_800E6990_cameraCtl.dataList[arg1].offset;
    }
    p->script = (s16 *)var;
}
