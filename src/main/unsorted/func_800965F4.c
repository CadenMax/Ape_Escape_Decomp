#include "ctx.h"

extern s32 func_80010CA4(s32);
extern u32 D_800DFEB8;

s32 func_800965F4(s32 arg0) {
    return (D_800DFEB8 >> func_80010CA4(arg0)) & 1;
}
