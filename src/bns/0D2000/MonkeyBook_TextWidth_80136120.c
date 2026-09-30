#include "ctx.h"

extern u8 D_80139230_glyphWidths[];

s32 MonkeyBook_TextWidth_80136120(u8 *arg0) {
    s32 sum;

    sum = 0;
    if (*arg0 != 0) {
        do {
            sum += D_80139230_glyphWidths[*arg0];
            arg0++;
        } while (*arg0 != 0);
    }
    return sum;
}
