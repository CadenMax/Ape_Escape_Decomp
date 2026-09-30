#include "ctx.h"
#include "zako.h"

void ZakoAI_Type13_EndKnockback_8013F3EC(Zako *obj) {
    if (obj->life == 0) {
        obj->flags.w &= ~0x200000;
    } else if (obj->velY >= 0x39) {
        obj->kbMode = 0;
        obj->unk8F = 0;
        obj->anim = 0;
        obj->flags.w &= ~0x100000;
        obj->animFrame = *obj->animTable;
        obj->state = 5;
    }
}
