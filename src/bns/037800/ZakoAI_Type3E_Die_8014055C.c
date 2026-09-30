#include "ctx.h"

void ZakoAI_Type3E_Die_8014055C(s32 arg0) {
    ZakoAI_Type3E_StopLoopSE_80140538();
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    Obj_PlaySE_80055424(arg0, 0x5F);
    Zako_Kill_80051EB8(arg0, 1);
}
