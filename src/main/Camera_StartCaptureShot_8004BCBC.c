#include "ctx.h"
#include "camera.h"

extern void Camera_StartScript_8004BB88(s32, s32, s32);
extern void Sound_PlaySE_800878D0(s32);
extern u16 D_800AE9D0_rand1;
extern s32 D_800B4E04_radarTarget;

extern CameraCtl D_800E6990_cameraCtl;

// SE 0x52, then forced table camera script 2 or 3 (bit 8 of the D_800AE9D0_rand1 = x*5+1 generator), clears radarView and D_800B4E04_radarTarget; caller func_8007C300 (player mode 8) case 0x26 and bns.0BC000
void Camera_StartCaptureShot_8004BCBC(void) {
    u16 temp_v0;

    Sound_PlaySE_800878D0(0x52);
    temp_v0 = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = temp_v0;
    Camera_StartScript_8004BB88(((temp_v0 >> 8) & 1) | 2, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    D_800E6990_cameraCtl.radarView = 0;
    D_800B4E04_radarTarget = 0;
}
