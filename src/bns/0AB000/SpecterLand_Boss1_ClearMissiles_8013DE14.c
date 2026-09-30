#include "ctx.h"
#include "specterboss1.h"

extern Boss1Missile D_80140948_missiles[];

void SpecterLand_Boss1_ClearMissiles_8013DE14(void) {
    s32 i;
    Boss1Missile *p;

    i = 3;
    p = D_80140948_missiles;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
