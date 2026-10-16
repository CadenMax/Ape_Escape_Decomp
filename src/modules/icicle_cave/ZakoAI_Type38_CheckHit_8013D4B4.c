#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    char pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} Unk88;

extern void Zako_TakeHit_80052600(void);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type38_CheckHit_8013D4B4(Zako *z) {
    if (z->state != 1 && (z->contact >> 28) == 0xB) {
        z->prevAnim = 3;
        z->anim = 5;
        z->animFrame = ((Unk88 *)z->animTable)->anim5Start;
        Zako_TakeHit_80052600();
        Zako_PlayHitEffect_80052884(z);
    }
}
