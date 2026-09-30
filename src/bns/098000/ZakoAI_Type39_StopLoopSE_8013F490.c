#include "ctx.h"
#include "zako.h"

extern void Sound_FreeLoopSlot_800881F8(s32 arg0);

void ZakoAI_Type39_StopLoopSE_8013F490(Zako *arg0) {
    s8 temp;

    temp = arg0->loopSE;
    if (temp != -1) {
        Sound_FreeLoopSlot_800881F8(temp);
    }
    arg0->loopSE = -1;
}
