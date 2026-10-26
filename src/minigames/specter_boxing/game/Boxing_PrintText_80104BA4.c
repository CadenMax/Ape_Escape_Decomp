#include "ctx.h"
#include "boxing.h"

extern u32 *D_80135D50_hudOt;
extern u8 D_8012C518_fontGlyphs[];
extern s16 D_80135D30_textClut;
extern s16 D_80135D1C_textTpage;

void Boxing_PrintText_80104BA4(void *msg) {
    Boxing_DrawText_80102150(msg, (s32)(D_80135D50_hudOt + 0xE), (struct Glyph *)D_8012C518_fontGlyphs, 0, D_80135D30_textClut, D_80135D1C_textTpage);
}
