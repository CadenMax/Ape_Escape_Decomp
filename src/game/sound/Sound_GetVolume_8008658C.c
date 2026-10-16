#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;

typedef struct {
    s32 seVol;                          // SoundState.seVol
    s32 bgmVol;                         // SoundState.bgmVol
} OutStruct;

s32 Sound_GetVolume_8008658C(OutStruct *out) {
    out->seVol = (s32) D_800BF730_sound.seVol;
    out->bgmVol = (s32) D_800BF730_sound.bgmVol;
    return 0;
}
