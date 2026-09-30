#include "ctx.h"
#include "zako.h"

void ZakoAI_Type42_HandleSignal_8013E8E4(Zako *arg0) {
    if (arg0->life != 0) {
        if (arg0->monkeySignal == 1) {
            if (!(arg0->flags.w & 1)) {
                arg0->flags.w |= 1;
                arg0->state = 2;
                arg0->anim = 0;
                arg0->animFrame = arg0->animTable[0];
            } else {
                arg0->flags.w &= ~1;
                arg0->state = 2;
                arg0->anim = 1;
                arg0->animFrame = arg0->animTable[2];
            }
        }
    } else {
        arg0->status = 2;
    }
}
