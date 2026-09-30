#include "ctx.h"
#include "zako.h"

extern void func_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type28_CheckSpikeHit_801405C8(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB && !((arg0->flags.w >> 1) & 1)) {
        arg0->prevAnim = arg0->anim;
        arg0->anim = arg0->hitAnim;
        arg0->animFrame = arg0->animTable[arg0->anim * 2];
        func_800573C0(arg0, 0, 0, 0);
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
