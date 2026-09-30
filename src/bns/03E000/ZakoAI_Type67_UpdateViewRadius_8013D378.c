#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_UpdateViewRadius_8013D378(Zako *arg0) {
    s32 base;

    if (arg0->type == 0x67) {
        base = 0x118;
    } else if (arg0->type == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }
    if ((arg0->flags.w >> 2) & 1) {
        arg0->viewRadius = base;
        return;
    }
    arg0->viewRadius = (arg0->posY - arg0->rootTrans[1]) * 2 + base;
}
