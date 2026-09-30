#include "ctx.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    u8 unk4[0x20];
} Thing;

extern u8 D_80141464_yesNoLabels[];
extern void MemCard_DrawText_80136000(void *, s16, s16, s32);
extern void Pause_DrawCursor_800821B0(s32, s32, s32);

s32 MemCard_DrawYesNo_8014001C(s32 arg0) {
    u8 *base;
    Thing *p;

    base = D_80141464_yesNoLabels;
    p = (Thing *)(base - 4);
    MemCard_DrawText_80136000(base, p[0].unk0, p[0].unk2, arg0 == 0);
    MemCard_DrawText_80136000(base + 0x24, p[1].unk0, p[1].unk2, arg0);
    Pause_DrawCursor_800821B0(0xC0, p[0].unk2 + arg0 * 20, 0x4C);
    return 0;
}
