#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern CameraActor *D_800B4E00_cameras;

void Camera_SetCurrent_80046DCC(s32 arg0) {
    D_800E6990_cameraCtl.curIdx = arg0;
    D_800E6990_cameraCtl.curType = D_800B4E00_cameras[arg0].type;
    D_800E6990_cameraCtl.cur = &D_800B4E00_cameras[arg0];
}
