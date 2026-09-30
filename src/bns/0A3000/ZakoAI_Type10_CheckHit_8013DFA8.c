#include "ctx.h"
#include "zako.h"

typedef struct Entry88 {
    u16 unk0;
    u16 unk2;
} Entry88;

extern void Zako_TakeHit_80052600(Zako *);
extern void Zako_PlayHitFX_80052884(Zako *);

s32 ZakoAI_Type10_CheckHit_8013DFA8(Zako *arg0) {
    if ((arg0->contact >> 0x1C) == 0xB) {
        arg0->flags.w &= 0xFF3FFFFF;
        arg0->prevAnim = arg0->anim;
        arg0->anim = arg0->hitAnim;
        arg0->animFrame = ((Entry88 *)arg0->animTable)[arg0->anim].unk0;
        Zako_TakeHit_80052600(arg0);
        Zako_PlayHitFX_80052884(arg0);
        return 1;
    }
    return 0;
}
