#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;

s32 Hud_ShowItemCounter_800959A0(s32 arg0) {
    s32 timer;

    D_800F4E70_hudPanels.flags |= 1;
    timer = D_800F4E70_hudPanels.itemTimer;
    if (arg0 != 0) {
        D_800F4E70_hudPanels.itemTimer = 0x4B;
        return 0;
    }
    if (timer < 0xE) {
        return 0;
    }
    if (timer >= 0x50) {
        D_800F4E70_hudPanels.itemTimer = 0;
        return 0;
    }
    if (timer < 0x50) {
        D_800F4E70_hudPanels.itemTimer = 8;
    }
    return 0;
}
