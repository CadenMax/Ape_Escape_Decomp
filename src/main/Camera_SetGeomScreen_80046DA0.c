#include "ctx.h"
#include "camera.h"

extern volatile CameraCtl D_800E6990_cameraCtl;
extern s32 func_8002FB10(u16 arg0);

void Camera_SetGeomScreen_80046DA0(s16 arg0) {
    D_800E6990_cameraCtl.geomScreen = arg0;
    func_8002FB10(arg0 & 0xFFFF);
}
