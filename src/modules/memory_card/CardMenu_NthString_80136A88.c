#include "ctx.h"

u8 *CardMenu_NthString_80136A88(u8 *str, s32 count) {
    s32 i;

    i = 0;

    if (count > 0) {
        do {
            if (*str == 0) {
                i++;
            }

            str++;
        } while (i < count);
    }

    return str;
}
