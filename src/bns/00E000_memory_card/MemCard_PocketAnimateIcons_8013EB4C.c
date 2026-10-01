#include "ctx.h"

typedef struct AnimEntry {
    s16 unk0;
    u16 unk2;
    u16 unk4;
    s16 unk6;
    u16 unk8;
    s16 unkA;
    u16 unkC;
} AnimEntry;

typedef struct AnimTarget {
    u8 unk0[0x14];
    s16 unk14;
} AnimTarget;

extern AnimTarget D_8013F2CC_pocketIcons[];
extern AnimEntry D_8013F58C_iconAnims[];

s32 MemCard_PocketAnimateIcons_8013EB4C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_8013F58C_iconAnims[i].unk8++;
        if ((s16) D_8013F58C_iconAnims[i].unk8 > D_8013F58C_iconAnims[i].unkA) {
            D_8013F58C_iconAnims[i].unk8 = 0;
            D_8013F58C_iconAnims[i].unk4++;
            if ((s16) D_8013F58C_iconAnims[i].unk4 >= D_8013F58C_iconAnims[i].unk6) {
                D_8013F58C_iconAnims[i].unk4 = 0;
            }
            D_8013F2CC_pocketIcons[D_8013F58C_iconAnims[i].unk0].unk14 =
                D_8013F58C_iconAnims[i].unkC + D_8013F58C_iconAnims[i].unk2 * D_8013F58C_iconAnims[i].unk4;
        }
    }
    return 0;
}
