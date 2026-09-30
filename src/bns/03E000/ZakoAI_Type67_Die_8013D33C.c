#include "ctx.h"

extern void Zako_SpawnHitEffect_800573C0(int, int, int, int);
extern void Zako_Kill_80051EB8(int, int);

void ZakoAI_Type67_Die_8013D33C(int z) {
    Zako_SpawnHitEffect_800573C0(z, 0, 0, 0);
    Zako_Kill_80051EB8(z, 1);
}
