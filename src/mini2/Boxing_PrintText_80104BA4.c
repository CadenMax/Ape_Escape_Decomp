#include "ctx.h"

extern u8 *D_800BCE4C;
extern u8 D_8012C518[];
extern s16 D_800BCE2C;
extern s16 D_800BCE18;
extern void Boxing_DrawText_80102150(s32, u8 *, u8 *, s32, s32, s32);

void Boxing_PrintText_80104BA4(s32 arg0) {
    Boxing_DrawText_80102150(arg0, D_800BCE4C + 0x38, D_8012C518, 0, D_800BCE2C, D_800BCE18);
}
