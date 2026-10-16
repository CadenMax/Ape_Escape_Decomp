#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyText D_8013FCC0_text;

void GalaxyMonkey_SetTextPalette_80138390(s32 pal) {
    D_8013FCC0_text.clut = ((pal + 0xF0) << 6) | 0x37;
}
