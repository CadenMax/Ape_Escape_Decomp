#include "ctx.h"
#include "amuseb1boss.h"

extern B1BossCtl D_80141880_bossCtl;
extern B1BossBody D_80142260_bossBody;

extern void SpecterLand_BossSetState_8013EF00(s32 arg0);
extern void SpecterLand_BossSetAnim_8013EF0C(B1BossBody *arg0, s32 arg1);

void SpecterLand_BossToIdle_8013EE74(void) {
    SpecterLand_BossSetState_8013EF00(1);
    SpecterLand_BossSetAnim_8013EF0C(&D_80142260_bossBody, 0);
    D_80141880_bossCtl.idleTimer = 0x1E;
    D_80141880_bossCtl.nearTimer = 0;
}
