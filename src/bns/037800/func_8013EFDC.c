#include "ctx.h"

extern void func_800573C0(s32, s32, s32, s32);
extern void func_8005218C(s32);
extern void func_80051EB8(s32, s32);

void func_8013EFDC(s32 arg0) {
    func_800573C0(arg0, 0, 0, 0);
    func_8005218C(arg0);
    func_80051EB8(arg0, 1);
}
