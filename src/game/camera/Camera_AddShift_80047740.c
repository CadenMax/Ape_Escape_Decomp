#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

void Camera_AddShift_80047740(s32 dx, s32 dy, s32 dz) {
    D_800E6990_cameraCtl.shift.vx = (u16) (D_800E6990_cameraCtl.shift.vx + dx);
    D_800E6990_cameraCtl.shift.vy = (u16) (D_800E6990_cameraCtl.shift.vy + dy);
    D_800E6990_cameraCtl.shift.vz = (u16) (D_800E6990_cameraCtl.shift.vz + dz);
}
