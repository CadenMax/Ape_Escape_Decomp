#include "ctx.h"
#include "tvtowerboss.h"

extern TVBossDebris D_80143F08_debris[];

void TVTower_ClearDebris_8013D52C(void) {
    s32 i;

    for (i = 79; i >= 0; i--) {
        D_80143F08_debris[i].life = 0;
    }
}
