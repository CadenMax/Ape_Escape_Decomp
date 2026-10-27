#include "ctx.h"
#include "boxing.h"

void Boxing_InitCrowdNoise_80110490(void) {
    s16 i;

    for (i = 0; i < 3; i++) {
        D_80135DDC_crowdVoices[i] = ~(i * 50);
    }

    D_80135DD0_crowdLevel = 0;
    D_80135DD6_crowdFadeRate = 0;
}
