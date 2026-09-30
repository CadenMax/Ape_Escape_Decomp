#include "ctx.h"
#include "galaxymonkey.h"

extern GalaxyText D_8013FCC0;

void GalaxyMonkey_ShowMessage_80138120(s16 x, s16 y, s32 text, s16 time) {
    D_8013FCC0.x = x;
    D_8013FCC0.y = y;
    D_8013FCC0.text = (u8 *)text;
    D_8013FCC0.time = time;
    D_8013FCC0.state = 1;
    D_8013FCC0.frame = 0;
    D_8013FCC0.msgClut = D_8013FCC0.clut;
}
