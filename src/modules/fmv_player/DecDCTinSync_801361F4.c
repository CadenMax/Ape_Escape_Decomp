#include "ctx.h"

extern s32 func_801364C0(void);
extern u32 DecDCT_ReadStatus_801365E8(void);

s32 DecDCTinSync_801361F4(s32 mode) {
    if (mode != 0) {
        return (DecDCT_ReadStatus_801365E8() >> 29) & 1;
    }

    return func_801364C0();
}
