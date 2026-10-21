#include "ctx.h"

extern u8 D_800B2800_fontWidths[];

s32 Font_StringWidth_800822C4(u8 *str) {
    s32 width;

    width = 0;

    while (*str != 0) {
        if (*str == 0xD) {
            break;
        }

        width += D_800B2800_fontWidths[*str];
        str++;
    }

    return width;
}
