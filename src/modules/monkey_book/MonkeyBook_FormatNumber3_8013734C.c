#include "ctx.h"

extern u8 D_801391E0_digitGlyphs[];

s32 MonkeyBook_FormatNumber3_8013734C(s16 num, u8 *buf) {
    int first;
    u8 second;

    buf[0] = D_801391E0_digitGlyphs[(s16)(num / 100)];
    if (buf[0] == 0x6A) {
        buf[0] = 0xEF;
    }

    first = buf[0];
    second = D_801391E0_digitGlyphs[(s16)((num % 100) / 10)];
    buf[1] = second;

    if (first == 0xEF) {
        if (second == 0x6A) {
            buf[1] = first;
        }
    }

    buf[2] = D_801391E0_digitGlyphs[(s16)(num % 10)];
    buf[3] = 0;
    return 0;
}
