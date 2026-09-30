#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type13_StartAttack_80140060(Zako *arg0) {
    arg0->state = 2;
    arg0->anim = 2;
    arg0->animFrame = arg0->animTable[4];
    Obj_PlaySE_80055424(arg0, 0x62);
}
