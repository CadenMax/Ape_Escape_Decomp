#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6A_ToIdle_8013E980(Zako *z) {
    z->state = 1;
    z->anim = 0;
    z->animFrame = *z->animTable;
}
