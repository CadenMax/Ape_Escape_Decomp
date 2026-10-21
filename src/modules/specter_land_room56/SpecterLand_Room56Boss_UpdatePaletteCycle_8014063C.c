#include "ctx.h"
#include "room56boss.h"
#include "game.h"

extern Room56BossCtl D_80144BE8_bossCtl;
extern Game D_800EC410_game;
extern void SpecterLand_Room56Boss_CopyClutRowC1_80140564(s32);

void SpecterLand_Room56Boss_UpdatePaletteCycle_8014063C(void) {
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

    SpecterLand_Room56Boss_CopyClutRowC1_80140564(val);
}
