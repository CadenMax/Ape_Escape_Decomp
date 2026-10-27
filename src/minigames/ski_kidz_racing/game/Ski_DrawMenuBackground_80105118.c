#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

void Ski_DrawMenuBackground_80105118(void) {
    s16 i;
    SPRT *p = D_8015EE68_menuBgSprites[D_801403D0_bufIdx];

    for (i = 0; i < 0x18; i++) {
        AddPrim(D_801403A4_curOt, p++);
    }

    AddPrim(D_801403A4_curOt, &D_8016F240_menuBgDrawModes[D_801403D0_bufIdx]);
    AddPrim(D_801403A4_curOt + 1, &D_80141E10_menuBgEdgeTiles[D_801403D0_bufIdx]);
    AddPrim(D_801403A4_curOt + 1, &D_8016F268_menuBgPanelTiles[D_801403D0_bufIdx]);
}
