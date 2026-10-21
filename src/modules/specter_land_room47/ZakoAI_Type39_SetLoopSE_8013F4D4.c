#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type39_StopLoopSE_8013F490(void);
extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void ZakoAI_Type39_SetLoopSE_8013F4D4(Zako *z, s32 se) {
    if (z->loopSE != -1) {
        ZakoAI_Type39_StopLoopSE_8013F490(); // takes z; it arrives through a0
    }

    z->loopSE = Sound_AddLoopEntry_8008850C(se | 0x7000, 0x1000, &z->posX);
}
