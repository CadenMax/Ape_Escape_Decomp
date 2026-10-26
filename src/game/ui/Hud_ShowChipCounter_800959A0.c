#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;

s32 Hud_ShowChipCounter_800959A0(s32 restart) {
    s32 timer;

    D_800F4E70_hudPanels.flags |= 1;
    timer = D_800F4E70_hudPanels.chipTimer;

    if (restart != 0) {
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
