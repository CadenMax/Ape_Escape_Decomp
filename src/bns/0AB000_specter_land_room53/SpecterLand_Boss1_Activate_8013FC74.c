#include "ctx.h"
#include "specterboss1.h"

extern Boss1Ctl D_801408C0_bossCtl;

void SpecterLand_Boss1_Activate_8013FC74(void) {
    D_801408C0_bossCtl.dormant = 0;
    D_801408C0_bossCtl.lockOnWait = 0x1E;
}
