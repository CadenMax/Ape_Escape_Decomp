#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;

s32 Hud_ShowMonkeyPanel_80095324(s32 hold) {
    HudPanels *p;

    p = &D_800F4E70_hudPanels;

    if (hold == 0) {
        p->monkeyTimer = 0x28;
    } else {
        p->monkeyTimer = 0;
    }

    p = &D_800F4E70_hudPanels;

    if (hold != 0) {
        p->monkeyPhase = 2;
    } else {
        p->monkeyPhase = 0;
    }

    D_800F4E70_hudPanels.flags |= 4;
    return 0;
}
