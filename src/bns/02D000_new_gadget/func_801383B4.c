#include "ctx.h"

typedef struct {
    u8 unk00[0x1C];
    u16 unk1C;
} Thing;

extern u32 *D_80138D10;

// Stores the 0x80154000 file's section at +0x1C in D_80138D10 (D_80138CE0_textCursor.counterLimits, read by NewGadget_RunScript_801374CC). Called from NewGadget_Update_80136954.
void func_801383B4(void) {
    Thing *base = (Thing *)0x80154000;
    D_80138D10 = (u32 *)((u8 *)base + (base->unk1C * 4));
}
