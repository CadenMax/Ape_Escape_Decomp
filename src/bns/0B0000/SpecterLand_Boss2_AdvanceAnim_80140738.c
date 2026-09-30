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
    u16 prev;
    u16 frame;
    AnimEntry *entry;

    prev = D_80144BE8_bossCtl.unk4;
    frame = prev + 1;
    D_80144BE8_bossCtl.unk4 = frame;
    entry = (AnimEntry *)((D_80144BE8_bossCtl.unk0 * 4) + D_80144BE8_bossCtl.unk8);
    if (frame == entry->unk2) {
        D_80144BE8_bossCtl.unk6 = 0;
    }
    if (entry->unk2 < frame) {
        if (D_80144BE8_bossCtl.unk7 == 1) {
            D_80144BE8_bossCtl.unk4 = prev;
            return;
        }
        D_80144BE8_bossCtl.unk4 = entry->unk0;
    }
}
