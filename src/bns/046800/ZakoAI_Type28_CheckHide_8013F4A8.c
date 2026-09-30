#include "ctx.h"
#include "zako.h"

extern void Zako_TurnToPlayer_8005698C(Zako *);
extern void ZakoAI_Type28_SpawnFx_8013F220(Zako *);

s32 ZakoAI_Type28_CheckHide_8013F4A8(Zako *arg0) {
    u32 temp_v1;

    Zako_TurnToPlayer_8005698C(arg0);
    temp_v1 = arg0->contact >> 0x1C;
    if (temp_v1 == 6) {
        arg0->state = (s8) temp_v1;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
        ZakoAI_Type28_SpawnFx_8013F220(arg0);
        return 1;
    }
    return 0;
}
