#include "ctx.h"
#include "zako.h"

void ZakoAI_Type1D_InitStats_8013E834(Zako *obj) {
    obj->shadowSize = 50;
    obj->turnSpeed = 91;
    obj->radius = 50;
    obj->collFlags = 0x8204;
    obj->attack = 0x600;
    obj->viewRadius = 60;
    obj->flags.w &= ~0x10000;
    obj->flags.w &= ~0x1000;
    obj->hitAnim = 2;
    obj->flags.w |= 0x200000;
    obj->drops = 0;
    obj->anim = 0;
    obj->animFrame = *obj->animTable;
    obj->unkA8 = 35;
}
