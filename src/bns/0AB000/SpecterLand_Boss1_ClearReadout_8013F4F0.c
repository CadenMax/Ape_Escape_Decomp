#include "ctx.h"

typedef struct Unk80140D30 {
    s32 unk0;
    s32 unk4;
    u8 unk8[0x12];
    u8 unk1A[0x12];
} Unk80140D30;

extern Unk80140D30 D_80140D30_readout;

void SpecterLand_Boss1_ClearReadout_8013F4F0(void) {
    s32 i;

    for (i = 0; i < 0x12; i++) {
        D_80140D30_readout.unk1A[i] = 0;
        D_80140D30_readout.unk0 = 0;
        D_80140D30_readout.unk4 = 0;
    }
}
