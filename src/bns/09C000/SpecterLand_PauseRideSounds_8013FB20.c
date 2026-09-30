#include "ctx.h"

extern s16 D_801434C0;
extern s16 D_801434C4;
extern s16 D_801434C8;
extern void Sound_ScaleSEVolume_80087C7C(s32, s32, s32, s32);

// Pause hook (level 0x1B only): arg 0 mutes the ride loops 0xAD/0xAE/0xAC, arg 1 restores them.
s32 SpecterLand_PauseRideSounds_8013FB20(s32 arg0) {
    if (arg0 == 0) {
        if (D_801434C0 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0, 0, 0x3C);
        }
        if (D_801434C4 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4, 0, 0x3C);
        }
        if (D_801434C8 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8, 0, 0x3C);
        }
    } else {
        if (D_801434C0 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAD, D_801434C0, 1, 1);
        }
        if (D_801434C4 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAE, D_801434C4, 1, 1);
        }
        if (D_801434C8 >= 0) {
            Sound_ScaleSEVolume_80087C7C(0xAC, D_801434C8, 1, 1);
        }
    }
    return 0;
}
