#include "ctx.h"
#include "zako.h"

extern void func_8013D7B8(void);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type3E_CheckHit_8013D810(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        func_8013D7B8();
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
