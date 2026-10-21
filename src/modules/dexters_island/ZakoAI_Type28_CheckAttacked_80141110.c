#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_80140E88(Zako *);

s32 ZakoAI_Type28_CheckAttacked_80141110(Zako *z) {
    u32 kind;

    Zako_TurnToPlayer_8005698C(z);
    kind = z->contact >> 0x1C;
    if (kind == 6) {
        z->state = kind;
        z->anim = 0;
        z->animFrame = *z->animTable;
        ZakoAI_Type28_SpawnEffect_80140E88(z);
        return 1;
    }

    return 0;
}
