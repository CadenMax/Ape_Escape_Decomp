#include "ctx.h"
#include "zako.h"
#include "camera.h"

void Zako_ShakeCamera_800553EC(Zako *z, void *shake) {
    if (!((z->flags.w >> 2) & 1)) {
        Camera_Shake_80048A20((s32)shake);
    }
}
