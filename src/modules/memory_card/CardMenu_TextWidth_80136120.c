#include "ctx.h"

extern u8 D_8013B04C_glyphWidths[];

s32 CardMenu_TextWidth_80136120(u8 *str) {
    s32 sum;

    sum = 0;

    if (*str != 0) {
        do {
            sum += D_8013B04C_glyphWidths[*str];
            str++;
        } while (*str != 0);
    }

    return sum;
}
