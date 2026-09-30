#include "ctx.h"

extern s16 D_800BCED8[3];
extern s16 D_800BCECC;
extern s16 D_800BCED2;

void Boxing_InitCrowdNoise_80110490(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_800BCED8[i] = ~(i * 50);
    }
    D_800BCECC = 0;
    D_800BCED2 = 0;
}
