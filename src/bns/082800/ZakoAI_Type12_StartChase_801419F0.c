#include "ctx.h"
#include "zako.h"

void ZakoAI_Type12_StartChase_801419F0(Zako *arg0) {
    arg0->state = 3;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    arg0->unkA8 = 0;
    arg0->flags.w |= 0x10000;
}
