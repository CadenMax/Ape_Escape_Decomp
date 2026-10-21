#include "ctx.h"

extern void Snd_SetSEPitchScale_800A36DC(s16 arg0, s16 arg1);

s32 Sound_SetSEPitch_80087D00(s32 arg0, s16 handle, s16 pitch) {
    if (handle < 0) {
        return -1;
    }

    Snd_SetSEPitchScale_800A36DC(handle, pitch);
    return 0;
}
