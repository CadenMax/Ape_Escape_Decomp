#include "ctx.h"

extern void func_80052058(s32, s32);

void func_8014102C(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        func_80052058(arg0, 0xC);
    } else {
        func_80052058(arg0, 6);
    }
}
