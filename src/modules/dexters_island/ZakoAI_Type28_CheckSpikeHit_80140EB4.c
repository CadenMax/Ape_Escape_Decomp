#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Unk88Entry;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type28_CheckSpikeHit_80140EB4(Zako *z) {
    if (((z->contact >> 28) == 0xB) && !((z->flags.w >> 1) & 1)) {
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = ((Unk88Entry *)z->animTable)[z->anim].start;
        Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}
