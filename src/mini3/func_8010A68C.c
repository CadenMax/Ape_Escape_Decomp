#include "ctx.h"

extern u32 *D_80116550;
extern u32 *D_8011654C;
extern void func_8010A6E0(s32, s32, s32, s32);

u32 func_8010A68C(u32 arg0) {
    *D_80116550 = arg0 | 0x10000000;
    return *D_8011654C & 0xFFFFFF;
}

void func_8010A6BC(s32 arg0, s32 arg1, s32 arg2) {
    func_8010A6E0(arg0, arg1, 0, arg2);
}
