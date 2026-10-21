#include "ctx.h"
#include "zako.h"

typedef struct {
    u16 start;                          // animTable entry start frame
    u16 end;                            // animTable entry end frame
} Unk88;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

s32 ZakoAI_Type10_CheckSpikeHit_80140900(Zako *e) {
    if ((e->contact >> 28) == 0xB) {
        e->flags.w &= 0xFF3FFFFF;
        e->prevAnim = e->anim;
        e->anim = e->hitAnim;
        e->animFrame = ((Unk88 *)e->animTable)[e->anim].start;
        Zako_TakeHit_80052600(e);
        Zako_PlayHitEffect_80052884(e);
        return 1;
    }

    return 0;
}
