#include "ctx.h"

extern void func_8014105C(s32 arg0, s32 arg1, s32 arg2);
extern void Obj_PlaySE_80055424(s32 arg0, s32 arg1);

void func_80141214(s32 arg0) {
    func_8014105C(arg0, 0, 0);
    Obj_PlaySE_80055424(arg0, 0xA0);
}
