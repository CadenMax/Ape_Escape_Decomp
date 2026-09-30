#include "ctx.h"

extern u8 D_801391E0_digitGlyphs[];

s32 MonkeyBook_FormatNumber3_8013734C(s16 arg0, u8 *arg1) {
    int first;
    u8 second;

    arg1[0] = D_801391E0_digitGlyphs[(s16)(arg0 / 100)];
    if (arg1[0] == 0x6A) {
        arg1[0] = 0xEF;
    }
    first = arg1[0];
    second = D_801391E0_digitGlyphs[(s16)((arg0 % 100) / 10)];
    arg1[1] = second;
    if (first == 0xEF) {
        if (second == 0x6A) {
            arg1[1] = first;
        }
    }
    arg1[2] = D_801391E0_digitGlyphs[(s16)(arg0 % 10)];
    arg1[3] = 0;
    return 0;
}
