#include "ctx.h"

s16 Snd_ApplyVolScale_801329A8(u16 vol, s32 scale) {
    s32 a;
    s32 b;
    s32 m;
    s16 ret;

    if (vol & 0x8000) {
        b = (vol & 0x7F) << 7;
        a = scale & 0x7FFF;
    } else {
        a = vol;
        b = scale & 0x7FFF;
    }

    m = a * b;
    a = m >> 12;
    ret = a;

    if (scale & 0x8000) {
        ret = 0x7FFF - a;
    }

    return ret;
}
