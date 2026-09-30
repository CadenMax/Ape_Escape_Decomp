#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type39_StopLoopSE_8013F490(void);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *arg0, s32 arg1) {
    if (arg0->loopSE != -1) {
        ZakoAI_Type39_StopLoopSE_8013F490();
    }
    arg0->loopSE = Sound_AddLoopEntry_8008850C(arg1 | 0x7000, 0x1000, &arg0->posX);
}
