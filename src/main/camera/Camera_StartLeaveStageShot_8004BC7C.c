#include "ctx.h"
#include "camera.h"

extern CameraCtl D_800E6990_cameraCtl;
extern void Camera_StartScript_8004BB88(s32, s32, s32);
extern void Camera_EndRadarView_80048768(void);

// forced table camera script 1 (forced, blend 0) and ends the radar view; caller Transition_LeaveStageInit_8009554C right after Player_WarpToEntrance(1, room, 1)
void Camera_StartLeaveStageShot_8004BC7C(void) {
    Camera_StartScript_8004BB88(1, 0, 0);
    D_800E6990_cameraCtl.forced = 1;
    D_800E6990_cameraCtl.blend = 0;
    Camera_EndRadarView_80048768();
}
