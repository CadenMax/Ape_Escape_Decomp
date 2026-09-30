#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern int D_80141A50_diveTrailRing;
extern void Effect_SpawnRings_800702E4(int, int *, int, int, int *);

void ZakoAI_Type10_DiveTrailFX_8013DBB8(Zako *arg0) {
    int x = arg0->attach1;

    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(x, &D_80141A50_diveTrailRing, 1, 0, (int *)&arg0->dir);
    }
}
