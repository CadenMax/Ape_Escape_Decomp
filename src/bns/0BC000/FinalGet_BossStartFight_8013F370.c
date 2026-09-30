#include "ctx.h"

extern u8 D_80142320_bossCtl;
extern void FinalGet_SetBossState_8013F398(int);

// // No caller found. BossInit leaves the boss inactive (D_80142320_bossCtl.unk0 = 1), and this is the only code that clears that flag, so something outside the code (probably cutscene data) must reach it.
void FinalGet_BossStartFight_8013F370(void) {
    D_80142320_bossCtl = 0;
    FinalGet_SetBossState_8013F398(1);
}
