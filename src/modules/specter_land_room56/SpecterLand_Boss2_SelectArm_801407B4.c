#include "ctx.h"
#include "specterboss2.h"

extern Boss2Part D_80144460_bossParts[];
extern Boss2Ctl D_80144BE8_bossCtl;

void SpecterLand_Boss2_SelectArm_801407B4(s32 arm) {
    if (D_80144460_bossParts[arm + 3].attach != 1) {
        arm ^= 1;
    }
    D_80144BE8_bossCtl.arm = arm;
    D_80144BE8_bossCtl.armPart = &D_80144460_bossParts[arm + 3];
}
