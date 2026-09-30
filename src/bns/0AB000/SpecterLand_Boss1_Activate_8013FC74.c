#include "ctx.h"

typedef struct UnkStruct801408C0 {
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x32];
    s8 unk3A;
} UnkStruct801408C0;

extern UnkStruct801408C0 D_801408C0_bossCtl;

void SpecterLand_Boss1_Activate_8013FC74(void) {
    D_801408C0_bossCtl.unk3A = 0;
    D_801408C0_bossCtl.unk04 = 0x1E;
}
