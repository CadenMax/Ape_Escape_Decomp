#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type6C_StartLoopSE_8013E22C(Zako *ent) {
    if (ent->loopSE == -1) {
        ent->loopSE = Sound_AddLoopEntry_8008850C(0x7065, 0x1000, &ent->posX);
    }
}
