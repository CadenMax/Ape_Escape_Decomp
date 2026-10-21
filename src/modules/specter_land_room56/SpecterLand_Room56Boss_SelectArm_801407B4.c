#include "ctx.h"
#include "room56boss.h"

extern Room56BossPart D_80144460_bossParts[];
extern Room56BossCtl D_80144BE8_bossCtl;

void SpecterLand_Room56Boss_SelectArm_801407B4(s32 arm) {
    if (D_80144460_bossParts[arm + 3].attach != 1) {
        arm ^= 1;
    }

    D_80144BE8_bossCtl.arm = arm;
    D_80144BE8_bossCtl.armPart = &D_80144460_bossParts[arm + 3];
}
