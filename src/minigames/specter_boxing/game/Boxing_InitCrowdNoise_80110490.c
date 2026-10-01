#include "ctx.h"

extern s16 D_800BCED8_crowdVoices[3];
extern s16 D_800BCECC_crowdLevel;
extern s16 D_800BCED2_crowdFadeRate;

void Boxing_InitCrowdNoise_80110490(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_800BCED8_crowdVoices[i] = ~(i * 50);
    }
    D_800BCECC_crowdLevel = 0;
    D_800BCED2_crowdFadeRate = 0;
}
