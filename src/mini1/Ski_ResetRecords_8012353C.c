#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
} P;

extern P D_80179D68[];
extern P D_80179C18[];
extern P D_80179C38[];
extern s16 D_800BCFA0[3];
extern s16 D_800BCFB0[3];
extern s16 D_800BCFC4[3];
extern s16 D_800BCF98[3];
extern u16 D_800BCED4;

void Ski_ResetRecords_8012353C(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_80179D68[i].x = 0x3E8;
        D_80179D68[i].y = 0;
        D_800BCFA0[i] = i % 5;
        D_80179C18[i] = D_80179D68[i];
        D_800BCFB0[i] = D_800BCFA0[i];
        D_80179C38[i].x = 0x3E8;
        D_80179C38[i].y = 0;
        D_800BCFC4[i] = (i + 3) % 5;
        D_800BCF98[i] = 0xC;
    }
    D_800BCED4 &= 0xBFFF;
}
