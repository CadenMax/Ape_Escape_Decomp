#include "ctx.h"
#include "zako.h"

void ZakoAI_Default_80055348(Zako *z) {
    u16 frame;

    if (!((z->flags.w >> 3) & 1)) {
        z->shadowSize = 0x32;
        z->turnSpeed = 0x5B;
        z->anim = 0;
        frame = *z->animTable;
        z->flags.w |= 8;
        z->animFrame = frame;
    }
}
