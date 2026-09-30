#include "ctx.h"

extern u8 D_8013B040_digitGlyphs[];

s32 MemCard_FormatNumber_80137C9C(s16 arg0, u8 *arg1) {
    s32 a;
    u8 b;

    arg1[0] = D_8013B040_digitGlyphs[(s16)(arg0 / 100)];
    if (arg1[0] == 0x6A) {
        arg1[0] = 0xEF;
    }
    a = arg1[0];
    b = D_8013B040_digitGlyphs[(s16)((arg0 % 100) / 10)];
    arg1[1] = b;
    if (a == 0xEF) {
        if (b == 0x6A) {
            arg1[1] = a;
        }
    }
    arg1[2] = D_8013B040_digitGlyphs[(s16)(arg0 % 10)];
    arg1[3] = 0;
    return 0;
}
