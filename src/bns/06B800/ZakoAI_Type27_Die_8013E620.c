#include "ctx.h"

void ZakoAI_Type27_Die_8013E620(s32 arg0) {
    ZakoAI_Type27_StopLoopSE_8013E5FC();
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    Obj_PlaySE_80055424(arg0, 0x5F);
    Zako_Kill_80051EB8(arg0, 1);
}
