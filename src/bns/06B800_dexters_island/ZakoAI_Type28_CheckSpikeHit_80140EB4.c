#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type28_CheckSpikeHit_80140EB4(Zako *z) {
    if (((z->contact >> 28) == 0xB) && !((z->flags.w >> 1) & 1)) {
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = ((Unk88Entry *)z->animTable)[z->anim].unk0;
        Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
        Zako_TakeHit_80052600(z);
        Zako_PlayHitFX_80052884(z);
    }
}
