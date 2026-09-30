#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(void);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void ZakoAI_Type27_StopLoopSE_8013E5FC(Zako *);

void ZakoAI_Type27_CheckSpikeHit_8013E670(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        Zako_TakeHit_80052600();
        Zako_PlayHitFX_80052884(arg0);
        ZakoAI_Type27_StopLoopSE_8013E5FC(arg0);
    }
}
