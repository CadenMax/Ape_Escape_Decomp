#include "ctx.h"
#include "camera.h"

extern s32 func_80047380(CameraActor *arg0);

void Camera_StartRecenter_80047674(CameraActor *arg0) {
    func_80047380(arg0);
    arg0->unk32 = 0x18;
    arg0->unk70 = arg0->yaw;
    arg0->unk74 = arg0->facing;
}
