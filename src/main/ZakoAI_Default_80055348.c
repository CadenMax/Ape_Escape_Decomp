#include "ctx.h"
#include "zako.h"

void ZakoAI_Default_80055348(Zako *arg0) {
    u16 val;

    if (!((arg0->flags.w >> 3) & 1)) {
        arg0->shadowSize = 0x32;
        arg0->turnSpeed = 0x5B;
        arg0->anim = 0;
        val = *arg0->animTable;
        arg0->flags.w |= 8;
        arg0->animFrame = val;
    }
}
