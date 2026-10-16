#include "ctx.h"
#include "room53boss.h"

extern Room53BossCtl D_801408C0_bossCtl;

void SpecterLand_Room53Boss_Activate_8013FC74(void) {
    D_801408C0_bossCtl.dormant = 0;
    D_801408C0_bossCtl.lockOnWait = 0x1E;
}
