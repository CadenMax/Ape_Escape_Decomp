#include "ctx.h"

typedef struct Struct800F4E70 {
    s8 unk0[0x8];
    s16 unk8;
    s16 unkA;
    s8 unkC[0x14];
    s32 unk20;
} Struct800F4E70;

extern Struct800F4E70 D_800F4E70_hudPanels;

s32 Hud_ShowMonkeyPanel_80095324(s32 arg0) {
    Struct800F4E70 *p;

    p = &D_800F4E70_hudPanels;
    if (arg0 == 0) {
        p->unk8 = 0x28;
    } else {
        p->unk8 = 0;
    }
    p = &D_800F4E70_hudPanels;
    if (arg0 != 0) {
        p->unkA = 2;
    } else {
        p->unkA = 0;
    }
    D_800F4E70_hudPanels.unk20 |= 4;
    return 0;
}
