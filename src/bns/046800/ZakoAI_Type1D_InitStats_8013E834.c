#include "ctx.h"
#include "zako.h"

void ZakoAI_Type1D_InitStats_8013E834(Zako *obj) {
    obj->unkA0 = 50;
    obj->turnSpeed = 91;
    obj->unk44 = 50;
    obj->unk4A = 0x8204;
    obj->unk48 = 0x600;
    obj->viewRadius = 60;
    obj->flags.w &= ~0x10000;
    obj->flags.w &= ~0x1000;
    obj->unkCD = 2;
    obj->flags.w |= 0x200000;
    obj->drops = 0;
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
    obj->unkA8 = 35;
}
