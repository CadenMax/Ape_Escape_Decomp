#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_8014139C_chargeTrailCone[];

extern void Effect_SpawnRings_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, void *arg4);

void ZakoAI_Type10_ChargeTrailEffect_8013DC94(Zako *z) {
    s32 pos = z->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(pos, D_8014139C_chargeTrailCone, 1, 0, &z->dir);
    }
}
