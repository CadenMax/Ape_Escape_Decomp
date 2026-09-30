#include "ctx.h"

extern void func_800A2374(s16 arg0);

s32 Sound_SetStereo_80087D3C(s16 arg0) {
    func_800A2374(arg0 ^ 1);
    return 0;
}
