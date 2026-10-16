#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyText D_8013FCC0_text;

void GalaxyMonkey_ShowMessage_80138120(s16 x, s16 y, s32 text, s16 time) {
    D_8013FCC0_text.x = x;
    D_8013FCC0_text.y = y;
    D_8013FCC0_text.text = (u8 *)text;
    D_8013FCC0_text.time = time;
    D_8013FCC0_text.state = 1;
    D_8013FCC0_text.frame = 0;
    D_8013FCC0_text.msgClut = D_8013FCC0_text.clut;
}
