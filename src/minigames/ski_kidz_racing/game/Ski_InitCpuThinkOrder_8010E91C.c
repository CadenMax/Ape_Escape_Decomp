#include "ctx.h"
#include "ski.h"

// Data other files use too (declared in their headers), defined in the file that owns it.
s16 D_80140458_cpuLookaheadBonus = 0;
s16 D_8014045A_cpuThinkSlot = 0;

void Ski_InitCpuThinkOrder_8010E91C(void) {
    s16 i;
    s16 j;
    s16 k;
    s16 r;

    D_8014045A_cpuThinkSlot = 0;
    D_80140458_cpuLookaheadBonus = 0x320;

    for (i = 0; i < 5; i++) {
        D_8016F288_cpuThinkOrder[i] = -1;
    }

    r = D_801403BE_sessionSeed;

    for (i = 0; i < 5; i++) {
        k = r & 7;
        k = k % 5;

        for (j = 0; j < 5; j++) {
            if (D_8016F288_cpuThinkOrder[(k + j) % 5] < 0) {
                D_8016F288_cpuThinkOrder[(k + j) % 5] = i;
                break;
            }
        }

        r >>= 3;
    }
}
