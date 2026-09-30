#include "ctx.h"

extern void Zako_SpawnHitEffect_800573C0(s32, s32, s32, s32);
extern void Zako_DropItems_8005218C(s32);
extern void Zako_Kill_80051EB8(s32, s32);

void ZakoAI_Type50_Die_8013EFDC(s32 z) {
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Zako_DropItems_8005218C(z);
    Zako_Kill_80051EB8(z, 1);
}
