#include "ctx.h"
#include "zako.h"

typedef struct Unk88 {
    char pad0[0x14];
    u16 unk14;
} Unk88;

extern void Zako_TakeHit_80052600(void);
extern void Zako_PlayHitFX_80052884(Zako *);

void ZakoAI_Type38_CheckHit_8013D4B4(Zako *arg0) {
    if (arg0->state != 1 && (arg0->contact >> 28) == 0xB) {
        arg0->prevAnim = 3;
        arg0->anim = 5;
        arg0->animFrame = ((Unk88 *)arg0->animTable)->unk14;
        Zako_TakeHit_80052600();
        Zako_PlayHitFX_80052884(arg0);
    }
}
