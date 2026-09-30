#include "ctx.h"
#include "zako.h"

extern void Camera_Shake_80048A20(void *arg0);

void Zako_ShakeCamera_800553EC(Zako *arg0, void *arg1) {
    if (!((arg0->flags.w >> 2) & 1)) {
        Camera_Shake_80048A20(arg1);
    }
}
