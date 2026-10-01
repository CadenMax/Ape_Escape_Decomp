#include "ctx.h"
#include "zako.h"

void ZakoAI_Type12_StartChase_801419F0(Zako *z) {
    z->state = 3;
    z->anim = 0;
    z->animFrame = *z->animTable;
    z->unkA8 = 0;
    z->flags.w |= 0x10000;
}
