#include "ctx.h"

extern u32 *D_80135D50_hudOt;
extern u8 D_8012C518_fontGlyphs[];
extern s16 D_80135D30_textClut;
extern s16 D_80135D1C_textTpage;
extern void Boxing_DrawText_80102150(s32, u32 *, u8 *, s32, s32, s32);

void Boxing_PrintText_80104BA4(s32 msg) {
    Boxing_DrawText_80102150(msg, D_80135D50_hudOt + 0xE, D_8012C518_fontGlyphs, 0, D_80135D30_textClut, D_80135D1C_textTpage);
}
