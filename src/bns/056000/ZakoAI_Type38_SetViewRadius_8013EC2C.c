#include "ctx.h"
#include "zako.h"

void ZakoAI_Type38_SetViewRadius_8013EC2C(Zako *arg0) {
    if ((arg0->flags.w >> 2) & 1) {
        arg0->viewRadius = 0xF0;
        return;
    }
    arg0->viewRadius = ((arg0->posY - arg0->rootTrans[1]) + 0x78) * 2;
}
