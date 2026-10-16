#include "ctx.h"
#include "room53boss.h"

extern Room53BossMissile D_80140948_missiles[];

void SpecterLand_Room53Boss_ClearMissiles_8013DE14(void) {
    s32 i;
    Room53BossMissile *p;

    i = 3;
    p = D_80140948_missiles;
    do {
        p->state = 0;
        i--;
        p++;
    } while (i >= 0);
}
