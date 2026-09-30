#include "ctx.h"

extern u8 D_8013B04C[];

s32 MemCard_TextWidth_80136120(u8 *arg0) {
    s32 sum;

    sum = 0;
    if (*arg0 != 0) {
        do {
            sum += D_8013B04C[*arg0];
            arg0++;
        } while (*arg0 != 0);
    }
    return sum;
}
