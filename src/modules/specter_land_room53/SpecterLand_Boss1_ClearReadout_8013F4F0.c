#include "ctx.h"
#include "specterboss1.h"

extern Boss1Readout D_80140D30_readout;

void SpecterLand_Boss1_ClearReadout_8013F4F0(void) {
    s32 i;

    for (i = 0; i < 0x12; i++) {
        D_80140D30_readout.len[i] = 0;
        D_80140D30_readout.cur = 0;
        D_80140D30_readout.timer = 0;
    }
}
