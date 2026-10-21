#include "ctx.h"

extern u8 D_80139230_glyphWidths[];

s32 MonkeyBook_TextWidth_80136120(u8 *str) {
    s32 sum;

    sum = 0;

    if (*str != 0) {
        do {
            sum += D_80139230_glyphWidths[*str];
            str++;
        } while (*str != 0);
    }

    return sum;
}
