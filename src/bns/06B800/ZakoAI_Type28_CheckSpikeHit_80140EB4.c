#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type28_CheckSpikeHit_80140EB4(Zako *arg0) {
    if (((arg0->contact >> 28) == 0xB) && !((arg0->flags.w >> 1) & 1)) {
        arg0->prevAnim = arg0->anim;
        arg0->anim = arg0->hitAnim;
        arg0->animFrame = ((Unk88Entry *)arg0->animTable)[arg0->anim].unk0;
        Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
