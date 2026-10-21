#include "ctx.h"
#include "zako.h"

void ZakoAI_Type3C_EndAttack_8013E7A8(Zako *obj) {
    if (obj->anim == 11) {
        obj->state = 12;

        switch (obj->flags.w & 1) {
        case 1:
            obj->anim = 12;
            obj->animFrame = obj->animTable[24];
            break;
        default:
            obj->anim = 13;
            obj->animFrame = obj->animTable[26];
        }
    } else {
        obj->state = 3;
        obj->anim = 0;
        obj->animFrame = obj->animTable[0];
    }
}
