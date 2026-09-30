#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct AnimState {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    u8 unk7;
    u32 unk8;
} AnimState;

extern AnimState D_80144BE8_bossCtl;

void SpecterLand_Boss2_AdvanceAnim_80140738(void) {
    u16 temp_a3;
    u16 temp_a0;
    AnimEntry *entry;

    temp_a3 = D_80144BE8_bossCtl.unk4;
    temp_a0 = temp_a3 + 1;
    D_80144BE8_bossCtl.unk4 = temp_a0;
    entry = (AnimEntry *)((D_80144BE8_bossCtl.unk0 * 4) + D_80144BE8_bossCtl.unk8);
    if (temp_a0 == entry->unk2) {
        D_80144BE8_bossCtl.unk6 = 0;
    }
    if (entry->unk2 < temp_a0) {
        if (D_80144BE8_bossCtl.unk7 == 1) {
            D_80144BE8_bossCtl.unk4 = temp_a3;
            return;
        }
        D_80144BE8_bossCtl.unk4 = entry->unk0;
    }
}
