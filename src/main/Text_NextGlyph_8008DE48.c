#include "ctx.h"

u8 *Text_NextGlyph_8008DE48(u8 *arg0, u16 *arg1) {
    u16 temp;
    u16 val;

    val = *arg0;
    arg0++;
    temp = val;
    if (temp == 0xA) {
        val = *arg0 | 0x100;
        arg0++;
    } else if (temp == 0xB) {
        val = *arg0 | 0x200;
        arg0++;
    }
    *arg1 = val;
    return arg0;
}
