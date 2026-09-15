#include "ctx.h"

extern u8 D_800DFD30[];
extern u8 D_800DFD48;

u8 func_80096660(s32 arg0) {
    if ((u32)(arg0 - 0x18) < 6) {
        return D_800DFD48;
    }
    return D_800DFD30[arg0];
}
