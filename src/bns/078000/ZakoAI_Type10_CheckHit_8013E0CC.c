#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013E0CC(Zako *arg0) {
    s32 ret;

    if ((arg0->contact >> 0x1C) != 0xB) {
        ret = 0;
    } else {
        arg0->flags.w &= 0xFF3FFFFF;
        arg0->prevAnim = arg0->anim;
        arg0->anim = arg0->hitAnim;
        arg0->animFrame = arg0->animTable[arg0->anim * 2];
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
        ret = 1;
    }
    return ret;
}
