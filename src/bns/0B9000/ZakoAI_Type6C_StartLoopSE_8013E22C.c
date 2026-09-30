#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type6C_StartLoopSE_8013E22C(Zako *ent) {
    if (ent->unk7C == -1) {
        ent->unk7C = Sound_AddLoopEntry_8008850C(0x7065, 0x1000, &ent->posX);
    }
}
