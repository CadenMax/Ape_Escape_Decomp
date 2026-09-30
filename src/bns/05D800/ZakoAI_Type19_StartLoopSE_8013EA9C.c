#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32 arg0, s32 arg1, void *arg2);

void ZakoAI_Type19_StartLoopSE_8013EA9C(Zako *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = Sound_AddLoopEntry_8008850C(0x705D, 0x1000, &obj->posX);
    }
}
