#include "ctx.h"

extern s16 D_801434C0_rollSEA;
extern s16 D_801434C4_rollSEB;
extern s16 D_801434C8_boardSE;
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);

// Pause hook (level 0x1B only): resume 0 mutes the ride loops 0xAD/0xAE/0xAC, resume 1 restores them.
s32 SpecterLand_PauseRideSounds_8013FB20(s32 resume) {
    if (resume == 0) {
        if (D_801434C0_rollSEA >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0_rollSEA, 0, 0x3C);
        }
        if (D_801434C4_rollSEB >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4_rollSEB, 0, 0x3C);
        }
        if (D_801434C8_boardSE >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8_boardSE, 0, 0x3C);
        }
    } else {
        if (D_801434C0_rollSEA >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0_rollSEA, 1, 1);
        }
        if (D_801434C4_rollSEB >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4_rollSEB, 1, 1);
        }
        if (D_801434C8_boardSE >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8_boardSE, 1, 1);
        }
    }
    return 0;
}
