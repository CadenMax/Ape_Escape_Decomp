#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type3E_StopLoopSE_80140538(void);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type3E_CheckHit_801405AC(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        ZakoAI_Type3E_StopLoopSE_80140538();
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
