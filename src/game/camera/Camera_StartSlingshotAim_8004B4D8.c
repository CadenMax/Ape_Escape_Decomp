#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern s32 StageActor_DenySlingshotAim_8005AB8C(void);
extern void Sound_PlaySE_800878D0(s32);

void Camera_StartSlingshotAim_8004B4D8(void) {
    if ((D_800E6990_cameraCtl.slingshotAim != 1) && (StageActor_DenySlingshotAim_8005AB8C() == 0)) {
        D_800E6990_cameraCtl.slingshotAim = 1;
        Sound_PlaySE_800878D0(4);
    }
}
