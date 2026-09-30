#include "ctx.h"

extern void Snd_SetMono_800A2374(s16 arg0);

s32 Sound_SetStereo_80087D3C(s16 arg0) {
    Snd_SetMono_800A2374(arg0 ^ 1);
    return 0;
}
