#include "ctx.h"

extern void GalaxyMonkey_SetTextPalette_80138390(int);
extern void GalaxyMonkey_DrawSmallText_8013850C(int, int, char *, int);
extern void Text_SetPos_8008DE90(short, short);
extern void Text_DrawGlyph_8008DAB0(int, int, int);
extern char D_8013EFCC_strPressToSkip[];

void GalaxyMonkey_DrawPressToSkip_8013DB28(s32 x, s32 y) {
    GalaxyMonkey_SetTextPalette_80138390(2);
    GalaxyMonkey_DrawSmallText_8013850C(x - 8, y, D_8013EFCC_strPressToSkip, 0x808080);
    Text_SetPos_8008DE90((s16) (x + 0x28), (s16) (y - 4));
    Text_DrawGlyph_8008DAB0(0x101, 0x1F0, 0);
    Text_DrawGlyph_8008DAB0(0x104, 0x1F0, 0);
}
