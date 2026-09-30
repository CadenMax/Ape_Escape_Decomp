#include "ctx.h"

extern s16 D_800BCE14;
extern s16 D_800BCE58;
extern s16 D_800BCE50;
extern s16 D_80135E78[];
extern s16 D_8012EE70[];
extern s16 D_80135E50[];

void Boxing_ResetRecords_801139A4(void) {
    s16 i;

    D_800BCE14 = 5;
    for (i = 0; i < D_800BCE14; i++) {
        D_80135E78[i] = D_8012EE70[i];
        D_80135E50[i] = 0x400;
    }

    for (; i < 20; i++) {
        D_80135E78[i] = 0;
        D_80135E50[i] = 0x400;
    }
    D_800BCE58 = 2000;
    D_800BCE50 = 50;
}
