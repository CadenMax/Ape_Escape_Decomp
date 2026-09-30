#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(Zako *);

void ZakoAI_Type1E_TakeHit_801401D4(Zako *arg0) {
    arg0->prevAnim = arg0->anim;
    Zako_TakeHit_80052600(arg0);
}
