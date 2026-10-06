#include "ctx.h"

extern u32 D_800DFEBC;
extern u32 D_800E07F0;

s32 func_80096620(s32 arg0) {
    D_800DFEBC |= 1 << arg0;
    D_800E07F0 = D_800DFEBC;
    return 0;
}
