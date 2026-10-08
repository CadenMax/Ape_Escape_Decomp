#include "ctx.h"
#include "zako.h"

extern void Zako_SetTypeModel_80052058(Zako *, s32);
extern void Zako_DisableCollision_80051E54(Zako *);

void ZakoAI_Type36_Wreck_8013F984(Zako *z) {
    z->state = 3;
    z->anim = 0;
    z->animFrame = *z->animTable;
    Zako_SetTypeModel_80052058(z, 0x9F);
    z->status = 1;
    Zako_DisableCollision_80051E54(z);
}
