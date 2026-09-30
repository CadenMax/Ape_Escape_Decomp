#include "ctx.h"

extern void Zako_SpawnHitEffect_800573C0(s32 a, s32 b, s32 c, s32 d);
extern void Zako_Kill_80051EB8(s32 a, s32 b);

void ZakoAI_Type67_Die_8013FD44(s32 arg0) {
    Zako_SpawnHitEffect_800573C0(arg0, 0, 0, 0);
    Zako_Kill_80051EB8(arg0, 1);
}
