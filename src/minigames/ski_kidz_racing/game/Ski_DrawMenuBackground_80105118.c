#include "ctx.h"

extern s16 D_801403D0_bufIdx;
extern u8 *D_801403A4_curOt;
typedef struct {
    u8 data[0x14];
} Ent;

extern Ent D_8015EE68_menuBgSprites[];
extern u8 D_8016F240_menuBgDrawModes[];
extern u8 D_80141E10_menuBgEdgeTiles[];
extern u8 D_8016F268_menuBgPanelTiles[];
extern void func_80127F58(u8 *, u8 *);

void Ski_DrawMenuBackground_80105118(void) {
    s16 i;
    Ent *p = &D_8015EE68_menuBgSprites[D_801403D0_bufIdx * 0x18];

    for (i = 0; i < 0x18; i++) {
        func_80127F58(D_801403A4_curOt, (u8 *)p++);
    }
    func_80127F58(D_801403A4_curOt, D_8016F240_menuBgDrawModes + D_801403D0_bufIdx * 12);
    func_80127F58(D_801403A4_curOt + 4, D_80141E10_menuBgEdgeTiles + D_801403D0_bufIdx * 16);
    func_80127F58(D_801403A4_curOt + 4, D_8016F268_menuBgPanelTiles + D_801403D0_bufIdx * 16);
}
