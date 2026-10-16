#include "ctx.h"
#include "zako.h"

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type27_StopLoopSE_8013E5FC(Zako *z) {
    Sound_FreeLoopSlot_800881F8(z->loopSE);
}
