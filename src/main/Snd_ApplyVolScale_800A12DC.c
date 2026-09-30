#include "ctx.h"

s16 Snd_ApplyVolScale_800A12DC(u16 arg0, s32 arg1) {
    s32 a;
    s32 b;
    s32 prod;
    s16 result;

    if (arg0 & 0x8000) {
        b = (arg0 & 0x7F) << 7;
        a = arg1 & 0x7FFF;
    } else {
        a = arg0;
        b = arg1 & 0x7FFF;
    }
    prod = a * b;
    a = prod >> 12;
    result = a;
    if (arg1 & 0x8000) {
        result = 0x7FFF - a;
    }
    return result;
}
