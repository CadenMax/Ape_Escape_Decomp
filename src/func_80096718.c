#include "ctx.h"

extern u8 D_800EC410[];
extern u8 D_800DFD30[];
extern u8 D_800DFD48;
extern s32 func_80097758(s32);

s32 func_80096718(s32 arg0) {
    if (func_80097758(arg0) != 0) {
        return 0;
    }
    if ((u32)(arg0 - 0x18) < 6U) {
        D_800DFD48 = D_800EC410[0x8136];
    } else {
        D_800DFD30[arg0] = D_800EC410[0x8136];
    }
    return 0;
}
