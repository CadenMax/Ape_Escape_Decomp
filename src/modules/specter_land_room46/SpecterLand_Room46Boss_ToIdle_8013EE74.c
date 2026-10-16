#include "ctx.h"
#include "room46boss.h"

extern Room46BossCtl D_80141880_bossCtl;
extern Room46BossBody D_80142260_bossBody;

extern void SpecterLand_Room46Boss_SetState_8013EF00(s32 arg0);
extern void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *arg0, s32 arg1);

void SpecterLand_Room46Boss_ToIdle_8013EE74(void) {
    SpecterLand_Room46Boss_SetState_8013EF00(1);
    SpecterLand_Room46Boss_SetAnim_8013EF0C(&D_80142260_bossBody, 0);
    D_80141880_bossCtl.idleTimer = 0x1E;
    D_80141880_bossCtl.farTimer = 0;
}
