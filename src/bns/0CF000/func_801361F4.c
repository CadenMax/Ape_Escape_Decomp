#include "ctx.h"

extern s32 func_801364C0(void);
extern u32 func_801365E8(void);

s32 func_801361F4(s32 arg0) {
    if (arg0 != 0) {
        return (func_801365E8() >> 29) & 1;
    }
    return func_801364C0();
}
