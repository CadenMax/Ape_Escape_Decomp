#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern s32 D_80144070_chargeTrailRing;
extern void Effect_SpawnRings_800702E4(s32 arg0, s32 *arg1, s32 arg2, s32 arg3, SVECTOR *arg4);

void ZakoAI_Type10_ChargeTrailEffect_8013DB70(Zako *self) {
    Zako *z = self;
    s32 attach = z->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(attach, &D_80144070_chargeTrailRing, 1, 0, &z->dir);
    }
}
