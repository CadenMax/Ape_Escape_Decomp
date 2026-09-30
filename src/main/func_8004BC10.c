#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern u8 D_800AF210;

extern void Camera_StartScript_8004BB88(s32, s32, s32);
extern void Camera_EndRadarView_80048768(void);
extern void Sound_PlaySE_800878D0(s32);

// forced table camera script 4 (Camera_StartScript(4,0,0), forced, blend 0), ends the radar view, sets unk3E (no zone check), 0x18 frames of the func_8004CED4 effect, SE 9 and 0xA; caller Transition_StageClearInit_8009551C (which also fades the BGM)
void func_8004BC10(void) {
    Camera_StartScript_8004BB88(4, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    Camera_EndRadarView_80048768();
    D_800E6990_cameraCtl.locked = 1;
    D_800AF210 = 0x18;
    Sound_PlaySE_800878D0(9);
    Sound_PlaySE_800878D0(0xA);
}
