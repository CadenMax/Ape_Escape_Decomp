#include "ctx.h"
#include "zako.h"

void ZakoAI_Type42_HandleSignal_8014020C(Zako *z) {
    if (z->life != 0) {
        if (z->monkeySignal == 1) {
            if (!(z->flags.w & 1)) {
                z->flags.w |= 1;
                z->state = 2;
                z->anim = 0;
                z->animFrame = z->animTable[0];
            } else {
                z->flags.w &= ~1;
                z->state = 2;
                z->anim = 1;
                z->animFrame = z->animTable[2];
            }
        }
    } else {
        z->status = 2;
    }
}
