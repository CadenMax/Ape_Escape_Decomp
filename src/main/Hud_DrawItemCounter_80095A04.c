#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;
extern s32 Hud_DrawItemCount_8005FDA0(void);

s32 Hud_DrawItemCounter_80095A04(void) {
    if (Hud_DrawItemCount_8005FDA0() != 0) {
        D_800F4E70_hudPanels.flags &= ~1;
    }
    return 0;
}
