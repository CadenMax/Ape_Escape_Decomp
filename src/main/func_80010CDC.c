#include "ctx.h"

extern u8 D_800A7CD8[];
extern u8 D_800A7D00[];
extern void *D_800A84C0;

s32 func_80010CDC(s32 arg0) {
    if (arg0 == 0) {
        D_800A84C0 = D_800A7CD8;
    } else {
        D_800A84C0 = D_800A7D00;
    }
    return 0;
}
