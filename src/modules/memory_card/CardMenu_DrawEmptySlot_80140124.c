#include "ctx.h"

typedef struct {
    s16 x;                              // row x (CardMenu_DrawText_80136000 x; -1 centres)
    s16 y;                              // row y (CardMenu_DrawText_80136000 y)
    u8 text[0x20];                      // row text in the module glyph encoding
} Unk80141;

extern Unk80141 D_801416E8_emptySlotLabels[2];
extern void CardMenu_DrawText_80136000(void *, s16, s32, s32);

s32 CardMenu_DrawEmptySlot_80140124(s32 slot) {
    s32 yOff;

    yOff = slot * 0x30;
    D_801416E8_emptySlotLabels[0].text[4] = slot + 0x6B;
    CardMenu_DrawText_80136000(D_801416E8_emptySlotLabels[0].text, D_801416E8_emptySlotLabels[0].x, D_801416E8_emptySlotLabels[0].y + yOff, 1);
    CardMenu_DrawText_80136000(D_801416E8_emptySlotLabels[1].text, D_801416E8_emptySlotLabels[1].x, D_801416E8_emptySlotLabels[1].y + yOff, 0);
    return 0;
}
