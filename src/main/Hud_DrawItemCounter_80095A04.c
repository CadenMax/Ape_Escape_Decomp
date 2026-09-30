#include "ctx.h"

typedef struct UnkStruct800F4E70 {
    u8 unk00[0x20];
    s32 unk20;
} UnkStruct800F4E70;

extern UnkStruct800F4E70 D_800F4E70_hudPanels;
extern s32 Hud_DrawItemCount_8005FDA0(void);

s32 Hud_DrawItemCounter_80095A04(void) {
    if (Hud_DrawItemCount_8005FDA0() != 0) {
        D_800F4E70_hudPanels.unk20 &= ~1;
    }
    return 0;
}
