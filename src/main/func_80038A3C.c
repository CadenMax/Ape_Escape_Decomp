#include "ctx.h"

extern void func_80035494(void);
extern s32 func_8003518C(void);
extern s16 func_80038140(s16);
extern void func_800350A0(s16);
extern s32 func_800386E8(void);

s32 func_80038A3C(s16 arg0, s16 arg1) {
    s16 temp;

    func_80035494();
    if ((arg0 != 0) || (func_8003518C() != 0)) {
        temp = func_80038140(arg1);
        if (temp == -1) {
            return 0;
        }
        func_800350A0(temp);
        return 1;
    }
    return func_800386E8();
}
