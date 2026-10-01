#include "ctx.h"
#include "finalget.h"

extern FinalGetBoss D_80142338_boss;
extern s8 D_80142322_orbLaunchSE;

extern void FinalGet_BindModel_8013D000(s32, FinalGetBoss *, FinalGetAnim **);
extern void FinalGet_OrbsClear_8013FFFC(void);

void FinalGet_BossPhase2Init_80140E70(void) {
    FinalGet_BindModel_8013D000(1, &D_80142338_boss, &D_80142338_boss.anims);
    D_80142338_boss.posY = -0xA00;
    D_80142338_boss.hp = 5;
    D_80142338_boss.undefeated = 1;
    D_80142338_boss.shield = 0xF;
    D_80142338_boss.timer = 0x78;
    D_80142338_boss.targetX = -0x100;
    D_80142338_boss.targetZ = -0x100;
    D_80142338_boss.radius = 0x80;
    D_80142338_boss.bob = 0;
    D_80142338_boss.invuln = 0;
    D_80142338_boss.knockZ = 0;
    D_80142338_boss.knockX = 0;
    D_80142338_boss.targetY = 0;
    D_80142338_boss.height = 0x100;
    FinalGet_OrbsClear_8013FFFC();
    D_80142322_orbLaunchSE = 0;
}
