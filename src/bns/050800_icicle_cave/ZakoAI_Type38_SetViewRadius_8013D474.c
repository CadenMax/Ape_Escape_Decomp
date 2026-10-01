#include "ctx.h"
#include "zako.h"

void ZakoAI_Type38_SetViewRadius_8013D474(Zako *z) {
    if ((z->flags.w >> 2) & 1) {
        z->viewRadius = 0xF0;
        return;
    }
    z->viewRadius = ((z->posY - z->rootTrans[1]) + 0x78) * 2;
}
