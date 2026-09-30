#include "ctx.h"
#include "zako.h"

typedef struct Sub8013E9B0 {
    char pad0[0x14];
    u16 unk14;
} Sub8013E9B0;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type38_CheckHit_8013E9B0(Zako *arg0) {
    if ((arg0->state != 1) && ((arg0->contact >> 0x1C) == 0xB)) {
        arg0->prevAnim = 3;
        arg0->anim = 5;
        arg0->animFrame = ((Sub8013E9B0 *)arg0->animTable)->unk14;
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
    }
}
