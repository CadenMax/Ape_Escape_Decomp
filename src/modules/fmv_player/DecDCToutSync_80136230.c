#include "ctx.h"

extern s32 func_80136554(void);
extern u32 DecDCT_ReadStatus_801365E8(void);

s32 DecDCToutSync_80136230(s32 mode) {
    if (mode != 0) {
        return (DecDCT_ReadStatus_801365E8() >> 24) & 1;
    }

    return func_80136554();
}
