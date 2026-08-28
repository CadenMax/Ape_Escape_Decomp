#include "ctx.h"

extern void func_800A337C(s32);
extern void func_800882E4(s16, s16);

s32 func_800881A8(s16 arg0, s32 arg1) {
    s16 val;

    if (arg1 < 0) {
        return 0;
    }
    val = arg1;
    func_800A337C(val);
    func_800882E4(arg0, val);
    return 0;
}
