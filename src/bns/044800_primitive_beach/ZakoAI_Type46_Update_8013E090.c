#include "ctx.h"
#include "zako.h"

void ZakoAI_Type46_Update_8013E090(Zako *obj) {
    if (!((obj->flags.w >> 3) & 1)) {
        obj->shadowSize = 50;
        obj->turnSpeed = 91;
        obj->size = 7;
        obj->attack = 1;
        obj->collFlags = 0x103;
        obj->state = 1;
        obj->anim = 0;
        obj->animFrame = *obj->animTable;
        obj->flags.w |= 8;
    }
}
