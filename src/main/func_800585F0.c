#include "ctx.h"
#include "zako.h"

extern s16 func_80058420(Zako *, u8, s8, s16);
extern void func_800584E8(Zako *, s8);

s32 func_800585F0(Zako *arg0, s16 arg1, s8 arg2, s8 arg3) {
    if (func_80058420(arg0, arg0->pathIdx, arg3, arg1) != 0) {
        func_800584E8(arg0, arg2);
        return 1;
    }
    return 0;
}
