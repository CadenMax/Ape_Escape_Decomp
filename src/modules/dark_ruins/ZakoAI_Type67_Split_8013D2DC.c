#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type67_SplitInto_8013D228(Zako *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);

void ZakoAI_Type67_Split_8013D2DC(Zako *z) {
    s32 nextType;
    u8 type;

    type = z->type;
    if (type == 0x67) {
        nextType = 0x68;
        ZakoAI_Type67_SplitInto_8013D228(z, nextType);
    } else if (type == 0x68) {
        nextType = 0x69;
        ZakoAI_Type67_SplitInto_8013D228(z, nextType);
    }

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
}
