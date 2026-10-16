#include "ctx.h"
#include "zako.h"

extern void *D_801440C4_chargeStartRing;
extern void Effect_SpawnRings_800702E4(void *, void *, int, int, SVECTOR *);

void ZakoAI_Type10_ChargeStartEffect_8013DB34(Zako *z) {
    void *attach = (void *)z->attach1;
    Effect_SpawnRings_800702E4(attach, &D_801440C4_chargeStartRing, 1, 0, &z->dir);
}
