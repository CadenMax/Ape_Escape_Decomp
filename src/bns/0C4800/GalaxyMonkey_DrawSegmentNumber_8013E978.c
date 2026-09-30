#include "ctx.h"

extern void GalaxyMonkey_DrawSegmentDigit_8013CAD4(s32, u8 *, void *, s32);

void GalaxyMonkey_DrawSegmentNumber_8013E978(u8 *arg0, void *arg1, s32 num) {
    s32 i;
    s32 d;

    arg0 += 0x90;
    for (i = 7; i >= 0; i--) {
        d = num % 10;
        num = num / 10;
        GalaxyMonkey_DrawSegmentDigit_8013CAD4(d, arg0, arg1, 2);
        arg0 -= 0x12;
    }
}
