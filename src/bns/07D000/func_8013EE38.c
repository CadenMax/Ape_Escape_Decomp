#include "ctx.h"

extern void func_8013D2E8(s32, s32, s32, s32, s32, s32);

void func_8013EE38(s32 arg0, s16 arg1) {
    func_8013D2E8(arg0, 0xC8, arg1, 0xC8, 1, 1);
    func_8013D2E8(arg0, -0xC8, arg1, 0xC8, 1, 0);
}
