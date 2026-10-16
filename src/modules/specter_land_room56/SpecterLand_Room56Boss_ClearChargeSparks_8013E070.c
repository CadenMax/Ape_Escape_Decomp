#include "ctx.h"
#include "room56boss.h"

extern Room56BossSpark D_80144FD8_chargeSparks[];

void SpecterLand_Room56Boss_ClearChargeSparks_8013E070(void) {
    s32 i;

    for (i = 0x1F; i >= 0; i--) {
        D_80144FD8_chargeSparks[i].life = 0;
    }
}
