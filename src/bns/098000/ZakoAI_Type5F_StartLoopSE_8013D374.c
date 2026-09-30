#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type5F_StartLoopSE_8013D374(Zako *arg0) {
    if (arg0->unk7C == -1) {
        arg0->unk7C = Sound_AddLoopEntry_8008850C(0x70AF, 0x1000, &arg0->posX);
    }
}
