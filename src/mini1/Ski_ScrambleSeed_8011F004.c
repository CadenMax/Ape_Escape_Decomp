#include "ctx.h"

s16 Ski_ScrambleSeed_8011F004(s16 arg0) {
    s32 v;
    s32 t;

    v = (arg0 - 0x789B) & 0xFFFF;
    t = v << 9;
    v = (t | (v >> 7)) ^ 0xBCDE;
    v &= 0xFFFF;
    t = v << 14;
    v = (t | (v >> 2)) + 0x1969;
    v &= 0xFFFF;
    t = v << 15;
    v = t | (v >> 1);
    return (s16)v;
}
