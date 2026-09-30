#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_8014139C_diveTrailRing[];

extern void Effect_SpawnRings_800702E4(s32 arg0, u8 *arg1, s32 arg2, s32 arg3, void *arg4);

void ZakoAI_Type10_DiveTrailFX_8013DC94(Zako *arg0) {
    s32 temp = arg0->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(temp, D_8014139C_diveTrailRing, 1, 0, &arg0->dir);
    }
}
