#include "ctx.h"

extern s16 D_8013FCC0;

void GalaxyMonkey_SetTextPalette_80138390(s32 arg0) {
    D_8013FCC0 = ((arg0 + 0xF0) << 6) | 0x37;
}
