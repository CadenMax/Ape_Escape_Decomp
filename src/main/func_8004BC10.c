#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800AF210;

extern void func_8004BB88(s32, s32, s32);
extern void func_80048768(void);
extern void Sound_PlaySE_800878D0(s32);

void func_8004BC10(void) {
    func_8004BB88(4, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    func_80048768();
    D_800E6990_cameraCtl.unk3E = 1;
    D_800AF210 = 0x18;
    Sound_PlaySE_800878D0(9);
    Sound_PlaySE_800878D0(0xA);
}
