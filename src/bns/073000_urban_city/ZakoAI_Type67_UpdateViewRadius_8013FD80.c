#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_UpdateViewRadius_8013FD80(Zako *obj) {
    s32 base;

    if (obj->type == 0x67) {
        base = 0x118;
    } else if (obj->type == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }
    if (obj->flags.bits.offscreen) {
        obj->viewRadius = base;
    } else {
        obj->viewRadius = (obj->posY - obj->rootTrans[1]) * 2 + base;
    }
}
