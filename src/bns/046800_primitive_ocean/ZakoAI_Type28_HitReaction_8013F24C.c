#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    u16 unk0;
    u16 unk2;
} Unk88;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type28_HitReaction_8013F24C(Zako *e) {
    if ((e->contact >> 28) == 0xB && ((e->flags.w >> 1) & 1) == 0) {
        e->prevAnim = e->anim;
        e->anim = e->hitAnim;
        e->animFrame = ((Unk88 *)e->animTable)[e->anim].unk0;
        Zako_SpawnHitEffect_800573C0(e, 0, 0, 0);
        Zako_TakeHit_80052600(e);
        Zako_PlayHitFX_80052884(e);
    }
}
