#include "ctx.h"

extern void Snd_SetSEPitchScale_800A36DC(s16 arg0, s16 arg1);

s32 Sound_SetSEPitch_80087D00(s32 arg0, s16 arg1, s16 arg2) {
    if (arg1 < 0) {
        return -1;
    }
    Snd_SetSEPitchScale_800A36DC(arg1, arg2);
    return 0;
}
