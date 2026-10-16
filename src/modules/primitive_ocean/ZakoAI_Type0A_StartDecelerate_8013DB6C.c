#include "ctx.h"
#include "zako.h"

void ZakoAI_Type0A_StartDecelerate_8013DB6C(Zako *z) {
    z->state = 2;
    z->anim = 3;
    z->animFrame = z->animTable[6];
    z->turnLeft = 0;
    z->unkA8 = 0x108;
    z->flags.w = z->flags.w & 0xFFFEFFFF;
}
