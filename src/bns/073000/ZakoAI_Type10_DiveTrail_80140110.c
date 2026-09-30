#include "ctx.h"
#include "zako.h"
#include "game.h"

extern Game D_800EC410_game;
extern u8 D_80141224_diveTrailRing[];
extern void Effect_SpawnRings_800702E4(int a, u8 *b, int c, int d, void *e);

void ZakoAI_Type10_DiveTrail_80140110(Zako *arg0) {
    Zako *p = arg0;
    int tmp = p->attach1;
    if (D_800EC410_game.frame & 1) {
        Effect_SpawnRings_800702E4(tmp, D_80141224_diveTrailRing, 1, 0, &p->dir);
    }
}
