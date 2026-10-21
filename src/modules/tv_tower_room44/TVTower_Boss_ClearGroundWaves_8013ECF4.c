#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossGroundWave D_80144570_groundWaves[2];

void TVTower_Boss_ClearGroundWaves_8013ECF4(void) {
    s32 i;
    TVBossGroundWave *p;

    i = 1;
    p = D_80144570_groundWaves;

    while (i >= 0) {
        p->state = 0;
        i--;
        p++;
    }
}
