#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void func_8004BB88(s32, s32, s32);
extern void func_80048768(void);

void func_8004BC7C(void) {
    func_8004BB88(1, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    func_80048768();
}
