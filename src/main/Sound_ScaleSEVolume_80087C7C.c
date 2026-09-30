#include "ctx.h"

extern void Snd_SetSEVolScale_800A3650(s16, s16, s16);

s32 Sound_ScaleSEVolume_80087C7C(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s16 sp10[2];
    s16 temp;

    if (arg1 < 0) {
        return -1;
    }
    temp = (arg2 << 12) / arg3;
    sp10[0] = temp;
    sp10[1] = temp;
    Snd_SetSEVolScale_800A3650(arg1, temp, temp);
    return 0;
}
