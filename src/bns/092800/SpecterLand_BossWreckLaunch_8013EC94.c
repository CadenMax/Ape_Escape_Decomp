#include "ctx.h"

typedef struct Unk801421C0 {
    s32 unk00[9];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30[17];
    s8 unk74;
    s8 unk75;
    s8 unk76;
    s8 unk77;
    s8 unk78;
    s8 unk79;
    s16 unk7A;
} Unk801421C0;

extern Unk801421C0 D_801421C0_wreck;

void SpecterLand_BossWreckLaunch_8013EC94(s16 arg0, s16 arg1, s16 arg2) {
    D_801421C0_wreck.unk78 = 0x14;
    D_801421C0_wreck.unk24 = arg0;
    D_801421C0_wreck.unk28 = arg1;
    D_801421C0_wreck.unk2C = arg2;
    D_801421C0_wreck.unk7A = -0x5A;
}
