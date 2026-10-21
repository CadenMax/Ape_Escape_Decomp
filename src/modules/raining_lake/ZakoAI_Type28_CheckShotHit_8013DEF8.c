#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_8013DC70(Zako *);

s32 ZakoAI_Type28_CheckShotHit_8013DEF8(Zako *z) {
    u32 hitType;

    Zako_TurnToPlayer_8005698C(z);
    hitType = z->contact >> 0x1C;
    if (hitType == 6) {
        z->state = (s8) hitType;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_8013DC70(z);
        return 1;
    }

    return 0;
}
