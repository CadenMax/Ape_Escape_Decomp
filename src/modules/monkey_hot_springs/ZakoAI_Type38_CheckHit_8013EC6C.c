#include "ctx.h"
#include "zako.h"

typedef struct SubStruct {
    u8 pad0[0x14];
    u16 anim5Start;                     // animTable[5].start
} SubStruct;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

void ZakoAI_Type38_CheckHit_8013EC6C(Zako *z) {
    if ((z->state != 1) && ((z->contact >> 0x1C) == 0xB)) {
        z->prevAnim = 3;
        z->anim = 5;
        z->animFrame = ((SubStruct *)z->animTable)->anim5Start;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
    }
}
