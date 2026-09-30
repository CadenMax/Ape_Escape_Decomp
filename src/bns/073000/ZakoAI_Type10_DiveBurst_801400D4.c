#include "ctx.h"
#include "zako.h"

extern void Effect_SpawnRings_800702E4(int, void *, int, int, void *);
extern int D_80141278_diveBurstRing;

void ZakoAI_Type10_DiveBurst_801400D4(Zako *arg0) {
    int x;
    x = arg0->attach1;
    Effect_SpawnRings_800702E4(x, &D_80141278_diveBurstRing, 1, 0, &arg0->dir);
}
