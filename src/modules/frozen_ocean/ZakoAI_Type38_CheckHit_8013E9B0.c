#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E9B0 {
    char pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} Sub8013E9B0;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type38_CheckHit_8013E9B0(Zako *z) {
    if ((z->state != 1) && ((z->contact >> 0x1C) == 0xB)) {
        z->prevAnim = 3;
        z->anim = 5;
        z->animFrame = ((Sub8013E9B0 *)z->animTable)->anim5Start;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}
