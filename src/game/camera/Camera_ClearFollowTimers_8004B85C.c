#include "ctx.h"
#include "camera.h"

extern CameraActor *D_800B4E00_cameras;
extern u8 D_800E69A8_camFollowCam;

// Clears the follow camera's (D_800E69A8_camFollowCam) follow timers swingTimer/blockHold/blockFrames/clearFrames (0x34-0x37); called by the boat and tank Ridden callbacks when Spike gets off
void Camera_ClearFollowTimers_8004B85C(void) {
    CameraActor *p = D_800B4E00_cameras + D_800E69A8_camFollowCam;
    p->swingTimer = 0;
    p->blockFrames = 0;
    p->blockHold = 0;
    p->clearFrames = 0;
}
