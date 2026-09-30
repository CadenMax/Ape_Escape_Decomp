#include "ctx.h"

extern void Zako_SpawnHitEffect_800573C0(s32, s32, s32, s32);
extern void Zako_DropItems_8005218C(s32);
extern void Zako_Kill_80051EB8(s32, s32);

void ZakoAI_Type50_Die_8013EFDC(s32 arg0) {
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    Zako_DropItems_8005218C(arg0);
    Zako_Kill_80051EB8(arg0, 1);
}
