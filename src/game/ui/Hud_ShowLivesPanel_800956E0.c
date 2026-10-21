#include "ctx.h"
#include "hud.h"

extern HudPanels D_800F4E70_hudPanels;

s32 Hud_ShowLivesPanel_800956E0(s32 hold, s32 flash) {
    HudPanels *p;

    p = &D_800F4E70_hudPanels;

    if (hold == 0) {
        p->livesTimer = 0x28;
    } else {
        p->livesTimer = 0;
    }

    p = &D_800F4E70_hudPanels;

    if (hold != 0) {
        p->livesPhase = 2;
    } else {
        p->livesPhase = 0;
    }

    p = &D_800F4E70_hudPanels;

    if (flash != 0) {
        p->livesFlash = 0x34;
    } else {
        p->livesFlash = 0;
    }

    p = &D_800F4E70_hudPanels;

    if (hold != 0) {
        p->hintsOffsetY = -0x14;
    } else {
        p->hintsOffsetY = 0;
    }

    D_800F4E70_hudPanels.flags |= 8;
    return 0;
}
