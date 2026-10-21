#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type67_SplitInto_8013FC30(Zako *z, s32 arg1);
extern void Zako_SpawnHitEffect_800573C0(Zako *z, s32 arg1, s32 arg2, s32 arg3);

void ZakoAI_Type67_Split_8013FCE4(Zako *z) {
    u8 type;

    type = z->type;
    if (type == 0x67) {
        ZakoAI_Type67_SplitInto_8013FC30(z, 0x68);
    } else if (type == 0x68) {
        ZakoAI_Type67_SplitInto_8013FC30(z, 0x69);
    }

    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
}
