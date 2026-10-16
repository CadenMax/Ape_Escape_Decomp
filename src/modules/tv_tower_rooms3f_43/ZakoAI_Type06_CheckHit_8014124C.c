#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(void);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type06_CheckHit_8014124C(Zako *actor) {
    if ((actor->contact >> 0x1C) == 0xB) {
        Zako_TakeHit_80052600();
        Zako_PlayHitEffect_80052884(actor);
    }
}
