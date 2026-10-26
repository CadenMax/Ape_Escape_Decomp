#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;

// skipDropIn != 0 (the pause screen) sets chipTimer straight to 0x4B, in the hold after the drop-in (Hud_DrawChipCount_8005FDA0:
// 0-0xE drop in, to 0x50 hold, slide out, done at 0x5B); 0 (collision.c, after it changes energyChips) restarts a finished counter (timer 0) and sets a shown one back to 8, inside the drop-in.
s32 Hud_ShowChipCounter_800959A0(s32 skipDropIn) {
    s32 timer;

    D_800F4E70_hudPanels.flags |= 1;
    timer = D_800F4E70_hudPanels.chipTimer;

    if (skipDropIn != 0) {
        D_800F4E70_hudPanels.chipTimer = 0x4B;
        return 0;
    }

    if (timer < 0xE) {
        return 0;
    }

    if (timer >= 0x50) {
        D_800F4E70_hudPanels.chipTimer = 0;
        return 0;
    }

    if (timer < 0x50) {
        D_800F4E70_hudPanels.chipTimer = 8;
    }

    return 0;
}
