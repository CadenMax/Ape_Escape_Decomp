#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern int D_80141A50_chargeTrailCone;
extern void Effect_SpawnRings_800702E4(int, int *, int, int, int *);

void ZakoAI_Type10_ChargeTrailEffect_8013DBB8(Zako *z) {
    int pos = z->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(pos, &D_80141A50_chargeTrailCone, 1, 0, (int *)&z->dir);
    }
}
