#include "ctx.h"

extern u8 *D_800BCE4C_hudOt;
extern u8 D_8012C518_fontGlyphs[];
extern s16 D_800BCE2C_textClut;
extern s16 D_800BCE18_textTpage;
extern void Boxing_DrawText_80102150(s32, u8 *, u8 *, s32, s32, s32);

void Boxing_PrintText_80104BA4(s32 msg) {
    Boxing_DrawText_80102150(msg, D_800BCE4C_hudOt + 0x38, D_8012C518_fontGlyphs, 0, D_800BCE2C_textClut, D_800BCE18_textTpage);
}
