#include "ctx.h"

extern u8 D_800B3700_textWidths[];

s32 Text_Width_8008DEFC(u8 *str) {
    s32 total;

    total = 0;

    while (*str != 0) {
        if (*str == 0xD) {
            break;
        }

        total += D_800B3700_textWidths[*str];
        str++;
    }

    return total;
}
