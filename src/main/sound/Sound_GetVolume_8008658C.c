#include "ctx.h"
#include "sound.h"

extern SoundState D_800BF730_sound;

typedef struct {
    s32 unk0;
    s32 unk4;
} OutStruct;

s32 Sound_GetVolume_8008658C(OutStruct *out) {
    out->unk0 = (s32) D_800BF730_sound.seVol;
    out->unk4 = (s32) D_800BF730_sound.bgmVol;
    return 0;
}
