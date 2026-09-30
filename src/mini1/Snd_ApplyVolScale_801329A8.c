#include "ctx.h"

s16 Snd_ApplyVolScale_801329A8(u16 arg0, s32 arg1) {
    s32 a;
    s32 b;
    s32 m;
    s16 ret;

    if (arg0 & 0x8000) {
        b = (arg0 & 0x7F) << 7;
        a = arg1 & 0x7FFF;
    } else {
        a = arg0;
        b = arg1 & 0x7FFF;
    }
    m = a * b;
    a = m >> 12;
    ret = a;
    if (arg1 & 0x8000) {
        ret = 0x7FFF - a;
    }
    return ret;
}
