#include "ctx.h"

extern s32 func_80136554(void);
extern u32 func_801365E8(void);

s32 func_80136230(s32 arg0) {
    if (arg0 != 0) {
        return (func_801365E8() >> 24) & 1;
    }
    return func_80136554();
}
