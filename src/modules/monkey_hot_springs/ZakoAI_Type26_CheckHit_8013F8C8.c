#include "ctx.h"
#include "zako.h"

typedef struct Entry {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type26_CheckHit_8013F8C8(Zako *a) {
    if (((a->contact >> 0x1C) == 0xB) && !((a->flags.w >> 1) & 1)) {
        a->prevAnim = a->anim;
        a->anim = a->hitAnim;
        a->animFrame = ((Entry *)a->animTable)[a->anim].start;
        Zako_SpawnHitEffect_800573C0(a, 0, 0, 0);
        Zako_TakeHit_80052600(a);
        Zako_PlayHitEffect_80052884(a);
    }
}
