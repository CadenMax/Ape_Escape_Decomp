#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;
extern s32 Sound_SetVolume_800863BC(s16 arg0, s16 arg1);

s32 Sound_RestoreVolume_800865D4(void) {
    D_800BF730_sound.seVol = D_800BF730_sound.savedSeVol;
    D_800BF730_sound.bgmVol = D_800BF730_sound.savedBgmVol;
    Sound_SetVolume_800863BC(D_800BF730_sound.savedSeVol, D_800BF730_sound.savedBgmVol);
    return 0;
}
