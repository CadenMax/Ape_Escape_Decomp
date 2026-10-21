#include "ctx.h"
#include "zako.h"

typedef struct Unk88Entry {
    u16 start;                          // first frame of the animation
    u16 unk2;
} Unk88Entry;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitEffect_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013DFF0(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        z->flags.w &= 0xFF3FFFFF;
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = ((Unk88Entry *)z->animTable)[z->anim].start;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitEffect_80052884(z);
        return 1;
    }

    return 0;
}
