#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnEffect_80140E88(Zako *);

s32 ZakoAI_Type28_CheckAttacked_80141110(Zako *arg0) {
    u32 state;

    Zako_TurnToPlayer_8005698C(arg0);
    state = arg0->contact >> 0x1C;
    if (state == 6) {
        arg0->state = state;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        ZakoAI_Type28_SpawnEffect_80140E88(arg0);
        return 1;
    }
    return 0;
}
