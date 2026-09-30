#include "ctx.h"

typedef struct UnkStruct80144BE8 {
    u8 unk0[0xC];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
    s16 unk10;
} UnkStruct80144BE8;

extern UnkStruct80144BE8 D_80144BE8_bossCtl;

extern void SpecterLand_Boss2_StartDroneAttack_8014092C(void);
extern void SpecterLand_Boss2_SetPaletteFlash_80140630(int);

// // Only caller is in segment 0B7000 (loaded at 0x80144000 with this module), room 0x56's gimmick 0 update.
void SpecterLand_Boss2_StartFight_80140A20(void) {
    SpecterLand_Boss2_StartDroneAttack_8014092C();
    D_80144BE8_bossCtl.unkC = 1;
    D_80144BE8_bossCtl.unk10 = 0;
    D_80144BE8_bossCtl.unkE = 0;
    SpecterLand_Boss2_SetPaletteFlash_80140630(0x32);
}
