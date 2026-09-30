#include "ctx.h"

void ZakoAI_Type3E_Die_8013D7C0(s32 z) {
    ZakoAI_Type3E_StopLoopSE_8013D7B8();
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Obj_PlaySE_80055424(z, 0x5F);
    Zako_Kill_80051EB8(z, 1);
}
