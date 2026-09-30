#include "ctx.h"

void ZakoAI_Type27_Die_8013E620(s32 z) {
    ZakoAI_Type27_StopLoopSE_8013E5FC();
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Obj_PlaySE_80055424(z, 0x5F);
    Zako_Kill_80051EB8(z, 1);
}
