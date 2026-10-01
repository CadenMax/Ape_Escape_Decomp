#include "ctx.h"
#include "zako.h"

void ZakoAI_Type67_UpdateViewRadius_8013D378(Zako *z) {
    s32 base;

    if (z->type == 0x67) {
        base = 0x118;
    } else if (z->type == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }
    if ((z->flags.w >> 2) & 1) {
        z->viewRadius = base;
        return;
    }
    z->viewRadius = (z->posY - z->rootTrans[1]) * 2 + base;
}
