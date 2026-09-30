#include "ctx.h"

extern s16 D_8013FCC0;

void GalaxyMonkey_SetTextPalette_80138390(s32 pal) {
    D_8013FCC0 = ((pal + 0xF0) << 6) | 0x37;
}
