#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern s32 Game_PlayerInControl_8005DCA8(void);
extern void Sound_PlaySE_800878D0(s32);

void Camera_DenyViewChange_800489AC(void) {
    if ((D_800E6990_cameraCtl.denyBlink == 0) && (D_800E6990_cameraCtl.forced == 0) && (Game_PlayerInControl_8005DCA8() != 0)) {
        D_800E6990_cameraCtl.denyBlink = 0xC;
        Sound_PlaySE_800878D0(0x30);
    }
}
