#include "ctx.h"
#include "zako.h"

void ZakoAI_Type0A_StartDecelerate_8013DB6C(Zako *arg0) {
    arg0->state = 2;
    arg0->anim = 3;
    arg0->animFrame = arg0->animTable[6];
    arg0->turnLeft = 0;
    arg0->unkA8 = 0x108;
    arg0->flags.w = arg0->flags.w & 0xFFFEFFFF;
}
