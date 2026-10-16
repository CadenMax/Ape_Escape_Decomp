#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type13_StartAttack_8013EFF8(Zako *z) {
    z->state = 2;
    z->anim = 2;
    z->animFrame = z->animTable[4];
    Obj_PlaySE_80055424(z, 0x62);
}
