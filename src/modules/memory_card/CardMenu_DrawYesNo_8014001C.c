#include "ctx.h"

typedef struct Thing {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8 text[0x20];                      // row text in the module glyph encoding
} Thing;

extern u8 D_80141464_yesNoLabels[];
extern void CardMenu_DrawText_80136000(void *, s16, s16, s32);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);

s32 CardMenu_DrawYesNo_8014001C(s32 sel) {
    u8 *base;
    Thing *p;

    base = D_80141464_yesNoLabels;
    p = (Thing *)(base - 4);
    CardMenu_DrawText_80136000(base, p[0].x, p[0].y, sel == 0);
    CardMenu_DrawText_80136000(base + 0x24, p[1].x, p[1].y, sel);
    Pause_DrawCursor_800821B0(0xC0, p[0].y + sel * 20, 0x4C);
    return 0;
}
