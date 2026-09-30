#include "ctx.h"
#include "specterboss2.h"
#include "game.h"

extern Boss2Ctl D_80144BE8_bossCtl;
extern Game D_800EC410_game;
extern void SpecterLand_Boss2_CopyClutRowC1_80140564(s32);

void SpecterLand_Boss2_UpdatePaletteCycle_8014063C(void) {
    s32 val;

    if (D_80144BE8_bossCtl.paletteFlash == 0) {
        val = (D_800EC410_game.frame / 6) % 10;
    } else {
        D_80144BE8_bossCtl.paletteFlash = D_80144BE8_bossCtl.paletteFlash - 1;
        val = D_80144BE8_bossCtl.paletteFlash % 10;
    }
    if (val >= 5) {
        val = 9 - val;
    }
    SpecterLand_Boss2_CopyClutRowC1_80140564(val);
}
