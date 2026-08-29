#include "ctx.h"

extern void func_8006974C(s32 a, s32 b, void *c, s32 d);
extern u8 D_80141F88[];

void func_8013DFB0(s32 arg0) {
    s32 var_s0;

    var_s0 = 0x10;
    do {
        func_8006974C(0xC9, arg0, D_80141F88, 0);
        func_8006974C(0xCA, arg0, D_80141F88, 0);
        var_s0 -= 1;
    } while (var_s0 > 0);
}
