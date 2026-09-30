#include "ctx.h"

typedef struct Struct800F4E70 {
    s8 unk0[0x4];
    s16 unk4;
    s8 unk6[0x6];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s8 unk12[0xE];
    s32 unk20;
} Struct800F4E70;

extern Struct800F4E70 D_800F4E70_hudPanels;

s32 Hud_ShowLivesPanel_800956E0(s32 arg0, s32 arg1) {
    Struct800F4E70 *p;

    p = &D_800F4E70_hudPanels;
    if (arg0 == 0) {
        p->unkC = 0x28;
    } else {
        p->unkC = 0;
    }
    p = &D_800F4E70_hudPanels;
    if (arg0 != 0) {
        p->unkE = 2;
    } else {
        p->unkE = 0;
    }
    p = &D_800F4E70_hudPanels;
    if (arg1 != 0) {
        p->unk10 = 0x34;
    } else {
        p->unk10 = 0;
    }
    p = &D_800F4E70_hudPanels;
    if (arg0 != 0) {
        p->unk4 = -0x14;
    } else {
        p->unk4 = 0;
    }
    D_800F4E70_hudPanels.unk20 |= 8;
    return 0;
}
