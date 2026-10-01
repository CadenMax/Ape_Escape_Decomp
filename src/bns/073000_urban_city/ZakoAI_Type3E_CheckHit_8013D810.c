#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type3E_StopLoopSE_8013D7B8(void);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type3E_CheckHit_8013D810(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        ZakoAI_Type3E_StopLoopSE_8013D7B8();
        Zako_TakeHit_80052600(z);
        Zako_PlayHitFX_80052884(z);
    }
}
