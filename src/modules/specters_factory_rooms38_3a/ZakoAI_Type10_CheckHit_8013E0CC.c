#include "ctx.h"
#include "zako.h"

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013E0CC(Zako *z) {
    s32 ret;

    if ((z->contact >> 0x1C) != 0xB) {
        ret = 0;
    } else {
        z->flags.w &= 0xFF3FFFFF;
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = z->animTable[z->anim * 2];
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
        ret = 1;
    }

    return ret;
}
