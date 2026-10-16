#include "ctx.h"
#include "finalget.h"

extern FinalGetCtl D_80142320_bossCtl;
extern void FinalGet_SetBossState_8013F398(int);

// No caller found (no jal or address word for 0x8013F370 in bns.0BC000 or main). BossInit leaves the boss inactive (D_80142320_bossCtl.inactive = 1), and this is the only code that clears that flag; what reaches it is unverified (the in-game records forced the boss active with a BossInit patch instead).
void FinalGet_BossStartFight_8013F370(void) {
    D_80142320_bossCtl.inactive = 0;
    FinalGet_SetBossState_8013F398(1);
}
