#include "ctx.h"
#include "zako.h"

typedef struct Entry88 {
    u16 unk0;
    u16 unk2;
} Entry88;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013DFA8(Zako *z) {
    if ((z->contact >> 0x1C) == 0xB) {
        z->flags.w &= 0xFF3FFFFF;
        z->prevAnim = z->anim;
        z->anim = z->hitAnim;
        z->animFrame = ((Entry88 *)z->animTable)[z->anim].unk0;
        Zako_TakeHit_80052600(z);
        Zako_PlayHitFX_80052884(z);
        return 1;
    }
    return 0;
}
