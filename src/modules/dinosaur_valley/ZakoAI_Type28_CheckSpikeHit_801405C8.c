#include "ctx.h"
#include "zako.h"

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type28_CheckSpikeHit_801405C8(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB && !((z->flags.w >> 1) & 1)) {
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = z->animTable[z->anim * 2];
        Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}
