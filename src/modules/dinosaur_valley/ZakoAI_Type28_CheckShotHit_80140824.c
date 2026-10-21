#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_8014059C(Zako *);

s32 ZakoAI_Type28_CheckShotHit_80140824(Zako *z) {
    u32 hit;

    Zako_TurnToPlayer_8005698C(z);
    hit = z->contact >> 0x1C;
    if (hit == 6) {
        z->state = (s8) hit;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_8014059C(z);
    } else {
        return 0;
    }

    return 1;
}
