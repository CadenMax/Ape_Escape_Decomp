#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct AnimCtl {
    u16 unk0;
    s16 unk2;
    s16 unk4;
    s8 unk6;
    s8 unk7;
    AnimEntry *unk8;
} AnimCtl;

extern AnimCtl D_80144BE8_bossCtl;

void SpecterLand_Boss2_SetAnim_801406F8(s32 arg0) {
    s16 temp;

    if (D_80144BE8_bossCtl.unk0 != arg0) {
        D_80144BE8_bossCtl.unk0 = arg0;
        temp = D_80144BE8_bossCtl.unk8[arg0].unk0;
        D_80144BE8_bossCtl.unk6 = 1;
        D_80144BE8_bossCtl.unk7 = 0;
        D_80144BE8_bossCtl.unk4 = temp;
    }
}
