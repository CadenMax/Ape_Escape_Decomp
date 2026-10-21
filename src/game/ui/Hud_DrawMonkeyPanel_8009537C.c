#include "ctx.h"
#include "hud.h"
#include "game.h"

extern Game D_800EC410_game;
extern HudPanels D_800F4E70_hudPanels;
extern void Hud_DrawMonkeyIcons_8005F310(s32, s32);

s32 Hud_DrawMonkeyPanel_8009537C(void) {
    s16 slideY;
    s16 t;
    s32 w;

    if (D_800EC410_game.stage == 0x1F) {
        return 0;
    }

    slideY = 0;

    switch (D_800F4E70_hudPanels.monkeyPhase) {
    case 0:
        t = 0x28;
        D_800F4E70_hudPanels.monkeyPhase = 1;
        D_800F4E70_hudPanels.monkeyTimer = t;
        slideY = t;
        break;
    case 1:
        t = D_800F4E70_hudPanels.monkeyTimer - 2;
        D_800F4E70_hudPanels.monkeyTimer = t;

        if (t < 0) {
            D_800F4E70_hudPanels.monkeyPhase = 2;
            D_800F4E70_hudPanels.monkeyTimer = 0x28;
        } else {
            slideY = t;
        }
        break;
    case 2:
        D_800F4E70_hudPanels.monkeyTimer -= 1;
        if (D_800F4E70_hudPanels.monkeyTimer < 0) {
            D_800F4E70_hudPanels.monkeyPhase = 3;
            D_800F4E70_hudPanels.monkeyTimer = 0x28;
        }
        break;
    case 3:
        t = D_800F4E70_hudPanels.monkeyTimer - 2;
        D_800F4E70_hudPanels.monkeyTimer = t;

        if (t < 0) {
            D_800F4E70_hudPanels.monkeyPhase = 4;
            slideY = 0x28 - t;
            w = slideY;
        } else {
            slideY = 0x28 - t;
            w = slideY;
        }

        if (w < 0) slideY = 0;
        break;
    case 4:
        D_800F4E70_hudPanels.flags &= ~4;
        return 0;
    }

    if (D_800EC410_game.stageMonkeys > 0) {
        Hud_DrawMonkeyIcons_8005F310(0x136, slideY + 0xD0);
    }

    return 0;
}
