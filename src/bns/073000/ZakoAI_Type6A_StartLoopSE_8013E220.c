#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type6A_StartLoopSE_8013E220(Zako *arg0) {
    if (arg0->loopSE == -1) {
        arg0->loopSE = Sound_AddLoopEntry_8008850C(0x7066, 0x1000, &arg0->posX);
    }
}
