#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void func_800469B0(s32 arg0);

void func_80046A98(void) {
    if (D_800E6990_cameraCtl.flashCount != 0) {
        D_800E6990_cameraCtl.flashCount--;
        func_800469B0(D_800E6990_cameraCtl.flashLevel);
        D_800E6990_cameraCtl.flashLevel += D_800E6990_cameraCtl.flashStep;
    }
}
