#include "ctx.h"

extern u8 *D_800BCE4C_hudOt;
extern u8 D_8012C518[];
extern s16 D_800BCE2C_textClut;
extern s16 D_800BCE18;
extern void Boxing_DrawText_80102150(s32, u8 *, u8 *, s32, s32, s32);

void Boxing_PrintText_80104BA4(s32 arg0) {
    Boxing_DrawText_80102150(arg0, D_800BCE4C_hudOt + 0x38, D_8012C518, 0, D_800BCE2C_textClut, D_800BCE18);
}
