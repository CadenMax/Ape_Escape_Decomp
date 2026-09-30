#include "ctx.h"
#include "zako.h"

extern void Zako_LoadModel_80052058(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type36_Wreck_8013F984(Zako *arg0) {
    arg0->state = 3;
    arg0->anim = 0;
    arg0->animFrame = *arg0->animTable;
    Zako_LoadModel_80052058(arg0, 0x9F);
    arg0->status = 1;
    Zako_DisableCollision_80051E54(arg0);
}
