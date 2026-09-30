#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type67_SplitInto_8013D228(Zako *, s32);
extern void Zako_SpawnHitEffect_800573C0(Zako *, s32, s32, s32);

void ZakoAI_Type67_Split_8013D2DC(Zako *arg0) {
    s32 var_a1;
    u8 temp_v1;

    temp_v1 = arg0->type;
    if (temp_v1 == 0x67) {
        var_a1 = 0x68;
        ZakoAI_Type67_SplitInto_8013D228(arg0, var_a1);
    } else if (temp_v1 == 0x68) {
        var_a1 = 0x69;
        ZakoAI_Type67_SplitInto_8013D228(arg0, var_a1);
    }
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
}
