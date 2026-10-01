#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type6B_StartLoopSE_8013F170(Zako *z, s32 se) {
    if (z->loopSE == -1) {
        z->loopSE = Sound_AddLoopEntry_8008850C(se | 0x7000, 0x1000, &z->posX);
    }
}
