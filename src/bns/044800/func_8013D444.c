#include "ctx.h"
#include "zako.h"

extern s32 func_80056ECC(Zako *arg0, s32 arg1);

void func_8013D444(Zako *arg0) {
    s32 temp;

    temp = func_80056ECC(arg0, 0x96);
    if (temp == 0) {
        temp = 0x3C;
    } else {
        temp = -0x3C;
    }
    arg0->viewRadius = temp;
    if (func_80056ECC(arg0, 0x64) != 0) {
        arg0->flags.w = arg0->flags.w | 0x80;
    } else {
        arg0->flags.w = arg0->flags.w & ~0x80;
    }
}
