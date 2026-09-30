#include "ctx.h"
#include "zako.h"

extern s32 Sound_AddLoopEntry_8008850C(s32, s32, void *);

void ZakoAI_Type19_StartLoopSE_8013E674(Zako *obj) {
    if (obj->unk7C == -1) {
        obj->unk7C = Sound_AddLoopEntry_8008850C(0x705D, 0x1000, &obj->posX);
    }
}
