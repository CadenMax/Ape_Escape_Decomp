#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsHitBySpike_80052660(void);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void Zako_CheckHit_800529C0(Zako *z) {
    if (((z->flags.w >> 12) & 1) && (Zako_IsHitBySpike_80052660() == 1)) {
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = z->animTable[z->anim * 2];
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}
