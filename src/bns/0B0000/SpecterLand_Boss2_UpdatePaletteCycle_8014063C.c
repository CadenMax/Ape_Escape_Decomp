#include "ctx.h"
#include "game.h"

typedef struct UnkStruct80144BE8 {
    u8 unk00[0x24];
    u16 unk24;
} UnkStruct80144BE8;

extern UnkStruct80144BE8 D_80144BE8_bossCtl;
extern Game D_800EC410_game;
extern void SpecterLand_Boss2_CopyClutRowC1_80140564(s32);

void SpecterLand_Boss2_UpdatePaletteCycle_8014063C(void) {
    s32 val;

    if (D_80144BE8_bossCtl.unk24 == 0) {
        val = (D_800EC410_game.frame / 6) % 10;
    } else {
        D_80144BE8_bossCtl.unk24 = D_80144BE8_bossCtl.unk24 - 1;
        val = D_80144BE8_bossCtl.unk24 % 10;
    }
    if (val >= 5) {
        val = 9 - val;
    }
    SpecterLand_Boss2_CopyClutRowC1_80140564(val);
}
