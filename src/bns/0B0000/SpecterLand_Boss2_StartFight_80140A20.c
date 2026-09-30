#include "ctx.h"
#include "specterboss2.h"

extern Boss2Ctl D_80144BE8_bossCtl;

extern void SpecterLand_Boss2_StartDroneAttack_8014092C(void);
extern void SpecterLand_Boss2_SetPaletteFlash_80140630(int);

// // Only caller is in segment 0B7000 (loaded at 0x80144000 with this module), room 0x56's gimmick 0 update.
void SpecterLand_Boss2_StartFight_80140A20(void) {
    SpecterLand_Boss2_StartDroneAttack_8014092C();
    D_80144BE8_bossCtl.state = 1;
    D_80144BE8_bossCtl.timer = 0;
    D_80144BE8_bossCtl.dormant = 0;
    SpecterLand_Boss2_SetPaletteFlash_80140630(0x32);
}
