#include "ctx.h"

s32 func_800315F0(void) {
    s32 v;
    asm volatile("cfc2 %0, $26" : "=r"(v));
    return v;
}
