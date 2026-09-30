#include "ctx.h"

typedef struct UnkStruct98 {
    u8 unk00[0x8C];
    u8 unk8C;
    u8 unk8D[0xB];
} UnkStruct98;

typedef struct UnkStructBE8 {
    u8 unk00[0x17];
    s8 unk17;
    UnkStruct98 *unk18;
} UnkStructBE8;

extern UnkStruct98 D_80144460_bossParts[];
extern UnkStructBE8 D_80144BE8_bossCtl;

void SpecterLand_Boss2_SelectArm_801407B4(s32 arm) {
    if (D_80144460_bossParts[arm + 3].unk8C != 1) {
        arm ^= 1;
    }
    D_80144BE8_bossCtl.unk17 = arm;
    D_80144BE8_bossCtl.unk18 = &D_80144460_bossParts[arm + 3];
}
