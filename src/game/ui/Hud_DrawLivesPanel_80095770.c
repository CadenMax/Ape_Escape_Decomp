#include "ctx.h"
#include "hud.h"
#include "game.h"

extern Game D_800EC410_game;
extern HudPanels D_800F4E70_hudPanels;
extern void Hud_DrawDigit_8005F7A0(s32, s32, s32);
extern void Hud_DrawNumber_8005F8AC(s32, s32, s32);
extern void Hud_DrawLivesIcon_8005F62C(s32, s32);

s32 Hud_DrawLivesPanel_80095770(void) {
    s16 slideY;
    s16 t;
    s32 w;
    s32 t2;
    s32 f;
    s16 numberY;
    s32 lim;
    s32 base;
    s16 n;
    HudPanels *p;

    slideY = 0;

    switch (D_800F4E70_hudPanels.livesPhase) {
    case 0:
        t = 0x28;
        D_800F4E70_hudPanels.livesPhase = 1;
        D_800F4E70_hudPanels.livesTimer = t;
        slideY = t;
        break;
    case 1:
        t = D_800F4E70_hudPanels.livesTimer - 2;
        D_800F4E70_hudPanels.livesTimer = t;

        if (t < 0) {
            D_800F4E70_hudPanels.livesPhase = 2;
            D_800F4E70_hudPanels.livesTimer = 0x28;
        } else {
            slideY = t;
        }
        break;
    case 2:
        D_800F4E70_hudPanels.livesTimer -= 1;
        if ((s16)D_800F4E70_hudPanels.livesTimer < 0) {
            D_800F4E70_hudPanels.livesPhase = 3;
            D_800F4E70_hudPanels.livesTimer = 0x28;
        }
        break;
    case 3:
        t2 = (u16)D_800F4E70_hudPanels.livesTimer - 2;
        D_800F4E70_hudPanels.livesTimer = t2;

        if ((s16)t2 < 0) {
            D_800F4E70_hudPanels.livesPhase = 4;
        }

        w = 0x28 - t2;
        slideY = w;

        if ((s16)w < 0) {
            slideY = 0;
        }
        break;
    case 4:
        D_800F4E70_hudPanels.flags &= ~8;
        return 0;
    }

    Hud_DrawDigit_8005F7A0(0x34, slideY + 0xD8, -1);
    f = 1;
    numberY = slideY + 0xD8;
    base = D_800EC410_game.lives;
    lim = base - 1;

    if (D_800F4E70_hudPanels.livesFlash != 0) {
        D_800F4E70_hudPanels.livesFlash--;
        lim = base - 2;

        if (D_800F4E70_hudPanels.livesFlash < 9) {
            numberY = slideY + 0xD7;
            n = f;
            numberY += (D_800F4E70_hudPanels.livesFlash & n) << n;
            lim = base - 1;
        } else if (D_800F4E70_hudPanels.livesFlash < 0x1A) {
            f = D_800F4E70_hudPanels.livesFlash & 2;
        }
    }

    if (f) {
        Hud_DrawNumber_8005F8AC(0x4C, numberY, lim);
    }

    Hud_DrawLivesIcon_8005F62C(0x14, slideY + 0xD0);
    p = &D_800F4E70_hudPanels;

    if (slideY < 0x1C) {
        p->hintsOffsetY = slideY - 0x1C;
    } else {
        p->hintsOffsetY = 0;
    }

    return 0;
}
