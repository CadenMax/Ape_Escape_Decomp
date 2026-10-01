#include "ctx.h"
#include "specterboss2.h"

extern Boss2Spark D_80144FD8_chargeSparks[];

void SpecterLand_Boss2_ClearChargeSparks_8013E070(void) {
    s32 i;

    for (i = 0x1F; i >= 0; i--) {
        D_80144FD8_chargeSparks[i].life = 0;
    }
}
