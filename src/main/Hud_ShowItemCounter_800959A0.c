#include "ctx.h"

typedef struct Struct800F4E70 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Struct800F4E70;

extern Struct800F4E70 D_800F4E70_hudPanels;

s32 Hud_ShowItemCounter_800959A0(s32 arg0) {
    s32 timer;

    D_800F4E70_hudPanels.unk20 |= 1;
    timer = D_800F4E70_hudPanels.unk0;
    if (arg0 != 0) {
        D_800F4E70_hudPanels.unk0 = 0x4B;
        return 0;
    }
    if (timer < 0xE) {
        return 0;
    }
    if (timer >= 0x50) {
        D_800F4E70_hudPanels.unk0 = 0;
        return 0;
    }
    if (timer < 0x50) {
        D_800F4E70_hudPanels.unk0 = 8;
    }
    return 0;
}
