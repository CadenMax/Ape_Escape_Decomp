#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;

s32 Sound_SaveVolume_800865B4(void) {
    D_800BF730_sound.savedSeVol = D_800BF730_sound.seVol;
    D_800BF730_sound.savedBgmVol = D_800BF730_sound.bgmVol;
    return 0;
}
