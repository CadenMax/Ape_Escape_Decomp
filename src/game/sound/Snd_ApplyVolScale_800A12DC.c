#include "ctx.h"

s16 Snd_ApplyVolScale_800A12DC(u16 vol, s32 scale) {
    s32 a;
    s32 b;
    s32 prod;
    s16 result;

    if (vol & 0x8000) {
        b = (vol & 0x7F) << 7;
        a = scale & 0x7FFF;
    } else {
        a = vol;
        b = scale & 0x7FFF;
    }

    prod = a * b;
    a = prod >> 12;
    result = a;

    if (scale & 0x8000) {
        result = 0x7FFF - a;
    }

    return result;
}
