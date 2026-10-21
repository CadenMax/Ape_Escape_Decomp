#include "ctx.h"

extern u8 D_8013B040_digitGlyphs[];

s32 CardMenu_FormatNumber_80137C9C(s16 value, u8 *buf) {
    s32 a;
    u8 b;

    buf[0] = D_8013B040_digitGlyphs[(s16)(value / 100)];
    if (buf[0] == 0x6A) {
        buf[0] = 0xEF;
    }

    a = buf[0];
    b = D_8013B040_digitGlyphs[(s16)((value % 100) / 10)];
    buf[1] = b;

    if (a == 0xEF) {
        if (b == 0x6A) {
            buf[1] = a;
        }
    }

    buf[2] = D_8013B040_digitGlyphs[(s16)(value % 10)];
    buf[3] = 0;
    return 0;
}
