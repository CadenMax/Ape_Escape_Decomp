#include "ctx.h"

extern s16 D_800BCF3C[2];

void func_80117FD0(s32 idx, s16 val) {
    D_800BCF3C[idx & 1] = val;
}
