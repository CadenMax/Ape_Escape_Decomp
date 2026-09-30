#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type67_SplitInto_8013FC30(Zako *arg0, s32 arg1);
extern void Zako_SpawnHitEffect_800573C0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);

void ZakoAI_Type67_Split_8013FCE4(Zako *arg0) {
    u8 temp;

    temp = arg0->type;
    if (temp == 0x67) {
        ZakoAI_Type67_SplitInto_8013FC30(arg0, 0x68);
    } else if (temp == 0x68) {
        ZakoAI_Type67_SplitInto_8013FC30(arg0, 0x69);
    }
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
}
