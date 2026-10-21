#include "ctx.h"

extern s16 D_800BF73E_soundBgmVolume;
extern s16 D_800BF740_soundSfxVolume;
extern void Snd_SetCDVolume_800A2AF4(s32, s32);

s32 Sound_SetCDVolume_80086320(s32 mode) {
    s16 vol;

    switch (mode) {
    case 0:
        vol = D_800BF73E_soundBgmVolume * 127 / 75;
        Snd_SetCDVolume_800A2AF4(vol, vol);
        break;
    case 1:
        vol = D_800BF740_soundSfxVolume;
        Snd_SetCDVolume_800A2AF4(vol, vol);
        break;
    case 2:
        Snd_SetCDVolume_800A2AF4(0, 0);
        break;
    default:
        Snd_SetCDVolume_800A2AF4(127, 127);
        break;
    }

    return 0;
}
