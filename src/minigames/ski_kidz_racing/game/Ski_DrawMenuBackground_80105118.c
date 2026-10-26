#include "ctx.h"
#include "libgpu.h"

extern s16 D_801403D0_bufIdx;
extern u32 *D_801403A4_curOt;
extern SPRT D_8015EE68_menuBgSprites[2][24];
extern DR_MODE D_8016F240_menuBgDrawModes[2];
extern TILE D_80141E10_menuBgEdgeTiles[2];
extern TILE D_8016F268_menuBgPanelTiles[2];
extern void AddPrim(u32 *, void *);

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
