#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_8013F220(Zako *);

s32 ZakoAI_Type28_CheckHide_8013F4A8(Zako *z) {
    u32 contact;

    Zako_TurnToPlayer_8005698C(z);
    contact = z->contact >> 0x1C;
    if (contact == 6) {
        z->state = (s8) contact;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_8013F220(z);
        return 1;
    }

    return 0;
}
