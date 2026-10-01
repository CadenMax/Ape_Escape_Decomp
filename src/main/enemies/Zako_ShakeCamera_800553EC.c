#include "ctx.h"
#include "zako.h"

extern void Camera_Shake_80048A20(void *arg0);

void Zako_ShakeCamera_800553EC(Zako *z, void *shake) {
    if (!((z->flags.w >> 2) & 1)) {
        Camera_Shake_80048A20(shake);
    }
}
