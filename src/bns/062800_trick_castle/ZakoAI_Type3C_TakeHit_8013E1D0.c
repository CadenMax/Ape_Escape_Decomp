#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(Zako *);

void ZakoAI_Type3C_TakeHit_8013E1D0(Zako *obj) {
    obj->prevAnim = obj->anim;
    Zako_TakeHit_80052600(obj);
}
