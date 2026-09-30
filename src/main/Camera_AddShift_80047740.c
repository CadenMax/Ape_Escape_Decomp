#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_AddShift_80047740(s32 arg0, s32 arg1, s32 arg2) {
    D_800E6990_cameraCtl.shift.vx = (u16) (D_800E6990_cameraCtl.shift.vx + arg0);
    D_800E6990_cameraCtl.shift.vy = (u16) (D_800E6990_cameraCtl.shift.vy + arg1);
    D_800E6990_cameraCtl.shift.vz = (u16) (D_800E6990_cameraCtl.shift.vz + arg2);
}
