#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnRings_800702E4(int, void *, int, int, void *);
extern int D_80141278_diveBurstRing;

void ZakoAI_Type10_DiveBurst_801400D4(Zako *z) {
    int attach;
    attach = z->attach1;
    Effect_SpawnRings_800702E4(attach, &D_80141278_diveBurstRing, 1, 0, &z->dir);
}
