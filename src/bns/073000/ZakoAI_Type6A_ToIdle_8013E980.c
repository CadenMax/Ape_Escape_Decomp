#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6A_ToIdle_8013E980(Zako *arg0) {
    arg0->state = 1;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
}
