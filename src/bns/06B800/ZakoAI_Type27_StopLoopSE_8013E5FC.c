#include "ctx.h"
#include "zako.h"

extern void Sound_FreeLoopSlot_800881F8(s32);

void ZakoAI_Type27_StopLoopSE_8013E5FC(Zako *arg0) {
    Sound_FreeLoopSlot_800881F8(arg0->loopSE);
}
