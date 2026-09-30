#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(void);
extern void Zako_PlayHitFX_80052884(Zako *);
extern void func_8013E5FC(Zako *);

void func_8013E670(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        Zako_TakeHit_80052600();
        Zako_PlayHitFX_80052884(arg0);
        func_8013E5FC(arg0);
    }
}
