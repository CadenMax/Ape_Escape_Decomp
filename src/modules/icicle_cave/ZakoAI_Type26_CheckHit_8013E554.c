#include "ctx.h"
#include "zako.h"

typedef struct Entry88 {
    u16 start;                          // Zako.animTable entry: first frame
    u16 end;                            // Zako.animTable entry: last frame
} Entry88;

extern void Zako_SpawnHitEffect_800573C0(Zako *, int, int, int);
extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type26_CheckHit_8013E554(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        if (((z->flags.w >> 1) & 1) == 0) {
            z->prevAnim = z->anim;
            z->anim = z->hitAnim;
            z->animFrame = ((Entry88 *)z->animTable)[z->anim].start;
            Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
            Zako_TakeHit_80052600(z);
            Zako_PlayHitEffect_80052884(z);
        }
    }
}
