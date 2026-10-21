#include "ctx.h"
#include "zako.h"

void ZakoAI_Type38_UpdateHeight_8013E970(Zako *z) {
    if ((z->flags.w >> 2) & 1) {
        z->height = 0xF0;
        return;
    }

    z->height = ((z->posY - z->rootTrans[1]) + 0x78) * 2;
}
