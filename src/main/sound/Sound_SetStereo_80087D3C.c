#include "ctx.h"

extern void Snd_SetMono_800A2374(s16 arg0);

s32 Sound_SetStereo_80087D3C(s16 stereo) {
    Snd_SetMono_800A2374(stereo ^ 1);
    return 0;
}
