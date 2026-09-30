#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

void ZakoAI_Type05Init_80053E1C(Zako *arg0) {
    arg0->shadowSize = 0x32;
    arg0->turnSpeed = 0xB6;
    arg0->collFlags = -0x7DFE;
    arg0->radius = 100;
    arg0->viewRadius = 0xE4;
    arg0->attack = 1;
    arg0->loopSE = -1;
    arg0->drops = 2;
    arg0->flags.w &= ~0x1000;
    arg0->hitAnim = 1;
    if (arg0->type == 0x31) {
        arg0->flags.w = (arg0->flags.w & ~0x3000000) | 0x2000000;
    }
    arg0->state = 9;
    arg0->anim = 4;
    arg0->animFrame = ((Entry *)arg0->animTable)[4].unk0;
}
