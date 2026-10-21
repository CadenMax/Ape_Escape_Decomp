#include "ctx.h"

extern void Snd_SetSEVolScale_800A3650(s16, s16, s16);

s32 Sound_ScaleSEVolume_80087C7C(s16 arg0, s16 handle, s16 num, s16 den) {
    s16 vol[2];
    s16 scale;

    if (handle < 0) {
        return -1;
    }

    scale = (num << 12) / den;
    vol[0] = scale;
    vol[1] = scale;
    Snd_SetSEVolScale_800A3650(handle, scale, scale);
    return 0;
}
