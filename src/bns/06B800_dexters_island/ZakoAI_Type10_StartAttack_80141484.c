#include "ctx.h"
#include "zako.h"

typedef struct Sub80141484 {
    u8 pad0[8];
    u16 start2;                         // animTable entry 2's start frame
} Sub80141484;

extern void Obj_PlaySE_80055424(Zako *, s32);

void ZakoAI_Type10_StartAttack_80141484(Zako *obj) {
    obj->state = 2;
    obj->anim = 2;
    obj->animFrame = ((Sub80141484 *)obj->animTable)->start2;
    Obj_PlaySE_80055424(obj, 0x62);
    obj->flags.w &= ~1;
}
