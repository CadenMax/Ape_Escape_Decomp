#include "ctx.h"
#include "libgpu.h"
#include "boxing.h"



void Boxing_ClearOTs_80117EC4(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        ClearOTag(D_801473D0_hudOts[i], 0x10);
        ClearOTag(D_801477A0_ots[i][0], 0x400);
        ClearOTag(D_801477A0_ots[i][1], 0x400);
    }
}

void Boxing_ClearVibration_80117F68(void) {
    s16 i;

    for (i = 0; i < 2; i++) {
        D_80135E38_vibSmallTimer[i] = 0;
        D_80135E40_vibLargeTimer[i] = 0;
        D_80135E3C_vibLevel[i] = 0;
    }
}
