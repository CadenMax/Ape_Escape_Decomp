#include "ctx.h"

typedef struct Struct800F4E70 {
    s8 unk0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} Struct800F4E70;

extern Struct800F4E70 D_800F4E70_hudPanels;
extern s16 D_800F4E8C;

void Hud_ShowCookies_8005E45C(s32 mode) {
    switch (mode) {
    case 0:
        D_800F4E8C = 0;
        break;
    case 1:
        if (D_800F4E70_hudPanels.unk20 & 0x10) {
            if (D_800F4E70_hudPanels.unk1C >= 0x15) {
                D_800F4E70_hudPanels.unk1C = 0x14;
            }
        } else {
            D_800F4E70_hudPanels.unk1C = 0;
        }
        break;
    }
    D_800F4E70_hudPanels.unk20 |= 0x10;
}
