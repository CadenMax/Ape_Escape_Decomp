#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;

extern void Sound_PlaySE_800878D0(s32);
extern s32 func_8005DCA8(void);
extern s32 func_8005AB20(void);
extern void func_800489AC(void);

void func_800483B8(void) {
    if ((D_800E6990_cameraCtl.lookMode != 1) && (func_8005DCA8() != 0) && (D_800E6990_cameraCtl.unk3E == 0) && (D_800E6990_cameraCtl.forced == 0)) {
        if (func_8005AB20() != 0) {
            func_800489AC();
            return;
        }
        D_800E6990_cameraCtl.lookMode = 1;
        Sound_PlaySE_800878D0(4);
    }
}
