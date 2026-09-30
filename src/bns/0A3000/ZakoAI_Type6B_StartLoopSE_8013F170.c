#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type6B_StartLoopSE_8013F170(Zako *arg0, s32 arg1) {
    if (arg0->loopSE == -1) {
        arg0->loopSE = Sound_AddLoopEntry_8008850C(arg1 | 0x7000, 0x1000, &arg0->posX);
    }
}
