#include "ctx.h"
#include "room46boss.h"

extern Room46BossCtl D_80141880_bossCtl;

extern void SpecterLand_Room46Boss_ToIdle_8013EE74(void);
extern void SpecterLand_Room46Boss_LoopSEStart_8013DF38(s32);
extern void Sound_PlaySE_800878D0(s32);

void SpecterLand_Room46Boss_StartFight_8013EEB8(void) {
    D_80141880_bossCtl.dormant = 0;
    SpecterLand_Room46Boss_ToIdle_8013EE74();
    D_80141880_bossCtl.attacks = 0;
    D_80141880_bossCtl.idleTimer = 0x5A;
    SpecterLand_Room46Boss_LoopSEStart_8013DF38(0xB1);
    Sound_PlaySE_800878D0(4);
}
