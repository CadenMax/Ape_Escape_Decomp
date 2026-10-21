#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // first frame of the animation
    u16 end;                            // last frame of the animation
} Entry;

void ZakoAI_Type05_21_31_Init_80053E1C(Zako *z) {
    z->shadowSize = 0x32;
    z->turnSpeed = 0xB6;
    z->collFlags = -0x7DFE;
    z->radius = 100;
    z->height = 0xE4;
    z->attack = 1;
    z->loopSE = -1;
    z->drops = 2;
    z->flags.w &= ~0x1000;
    z->hitAnim = 1;

    if (z->type == 0x31) {
        z->flags.w = (z->flags.w & ~0x3000000) | 0x2000000;
    }

    z->state = 9;
    z->anim = 4;
    z->animFrame = ((Entry *)z->animTable)[4].start;
}
