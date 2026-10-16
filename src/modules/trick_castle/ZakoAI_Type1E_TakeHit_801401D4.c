#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(Zako *);

void ZakoAI_Type1E_TakeHit_801401D4(Zako *z) {
    z->prevAnim = z->anim;
    Zako_TakeHit_80052600(z);
}
